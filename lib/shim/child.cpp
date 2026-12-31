// Run a step of OCCT in a second process.
#include "child.hpp"

#include <BRepPrimAPI_MakeBox.hxx>
#include <BinTools.hxx>

#include <cerrno>
#include <chrono>
#include <cmath>
#include <csignal>
#include <cstdlib>
#include <sstream>

#include <fcntl.h>
#include <poll.h>
#include <sys/prctl.h>
#include <sys/resource.h>
#include <sys/wait.h>
#include <unistd.h>

// The first byte of the answer of the child.
enum { SHAPE = 'S', NOTHING = 'N', ERROR = 'E' };

static std::string answer_of(const std::function<TopoDS_Shape()> &make) {
    try {
        const TopoDS_Shape s = make();
        if (s.IsNull()) return std::string(1, NOTHING);
        std::ostringstream bytes;
        bytes << (char)SHAPE;
        BinTools::Write(s, bytes);
        return bytes.str();
    } catch (const Standard_Failure &e) {
        return (char)ERROR + std::string(e.ExceptionType()) + (*e.what() ? std::string(": ") + e.what() : "");
    } catch (const std::exception &e) {
        return (char)ERROR + std::string(e.what());
    }
}

[[noreturn]] static void run_child(int out, const std::function<TopoDS_Shape()> &make) {
    prctl(PR_SET_PDEATHSIG, SIGKILL);    // stop if the parent stops
    // a crash must stop only this process, with no report and no file
    for (const int s : {SIGSEGV, SIGABRT, SIGFPE, SIGBUS, SIGILL, SIGPIPE}) std::signal(s, SIG_DFL);
    const rlimit none{0, 0};
    setrlimit(RLIMIT_CORE, &none);
    const std::string answer = answer_of(make);
    for (size_t at = 0; at < answer.size();) {
        const ssize_t n = write(out, answer.data() + at, answer.size() - at);
        if (n < 0 && errno != EINTR) _exit(1);
        if (n > 0) at += (size_t)n;
    }
    _exit(0);    // do not run the exit functions of the parent
}

// Read all the bytes that the child sends. False: the time ended.
static bool read_all(int in, double seconds, std::string &bytes) {
    using Clock = std::chrono::steady_clock;
    const auto end = Clock::now() + std::chrono::duration_cast<Clock::duration>(std::chrono::duration<double>(seconds));
    std::vector<char> buffer(1 << 16);
    for (;;) {
        const auto left = std::chrono::duration_cast<std::chrono::milliseconds>(end - Clock::now()).count();
        if (left <= 0) return false;
        pollfd p{in, POLLIN, 0};
        const int ready = poll(&p, 1, (int)std::min<long long>(left, 1000));
        if (ready < 0 && errno != EINTR) throw std::runtime_error("poll failed");
        if (ready <= 0) continue;
        const ssize_t n = read(in, buffer.data(), buffer.size());
        if (n == 0) return true;
        if (n < 0 && errno != EINTR) throw std::runtime_error("read failed");
        if (n > 0) bytes.append(buffer.data(), (size_t)n);
    }
}

TopoDS_Shape in_child(double seconds, const std::function<TopoDS_Shape()> &make) {
    if (seconds <= 0) return make();
    int ends[2];
    if (pipe2(ends, O_CLOEXEC) != 0) throw std::runtime_error("can not make a pipe");
    const pid_t pid = fork();
    if (pid < 0) {
        close(ends[0]);
        close(ends[1]);
        throw std::runtime_error("can not start a second process");
    }
    if (pid == 0) run_child(ends[1], make);
    close(ends[1]);
    std::string bytes, failure;
    bool complete = false;
    try {
        complete = read_all(ends[0], seconds, bytes);
        if (!complete) failure = "OCCT gave no result in " + std::to_string((int)std::ceil(seconds)) + " s";
    } catch (const std::exception &e) {
        failure = e.what();
    }
    close(ends[0]);
    if (!complete) kill(pid, SIGKILL);    // only the child that this function started
    int state = 0;
    while (waitpid(pid, &state, 0) < 0 && errno == EINTR) {}
    if (!failure.empty()) throw std::runtime_error(failure);
    if (WIFSIGNALED(state) || bytes.empty()) throw std::runtime_error("OCCT stopped the second process");
    if (bytes[0] == ERROR) throw std::runtime_error(bytes.substr(1));
    if (bytes[0] == NOTHING) return TopoDS_Shape();
    std::istringstream in(bytes.substr(1));
    TopoDS_Shape out;
    BinTools::Read(out, in);
    if (out.IsNull()) throw std::runtime_error("can not read the shape of the second process");
    return out;
}

extern "C" {
// Only for the tests of in_child. kind: 0 a block, 1 no shape, 2 an exception, 3 a crash, 4 a loop with no end.
int32_t bc_child_test(void *p, int32_t kind, double seconds, uint32_t *out) {
    return guard(p, [&](Ctx *c) -> int32_t {
        const TopoDS_Shape s = in_child(seconds, [&]() -> TopoDS_Shape {
            if (kind == 1) return TopoDS_Shape();
            if (kind == 2) throw std::runtime_error("an exception in the second process");
            if (kind == 3) std::abort();
            if (kind == 4) for (volatile int i = 0;; i = i + 1) {}
            return BRepPrimAPI_MakeBox(1.0, 2.0, 3.0).Shape();
        });
        return s.IsNull() ? (int32_t)EMPTY : put(c, s, out);
    });
}
}
