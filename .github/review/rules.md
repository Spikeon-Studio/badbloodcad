# The rules of the rule review

The rule review (`.github/workflows/rule-review.yml`) reads this file from the base branch of each pull request. Claude compares the diff with each rule and reports each break of a rule. A finding stops the check `Rule review`.

If a program can check a rule, write the program too. `tools/docs.py` and `tools/removals.py` are examples. A program is more reliable than a review.

## How to report

- Report only a break that the diff makes or makes worse. Do not report old code that the diff does not touch.
- Cite one rule ID for each finding. If no rule applies, do not report it.
- Give the file and the line of the diff. Say what to do in its place.
- If you are not sure, read the code around the change and the shared code that the rule names. Do not guess.

## The request

### `fix-the-real-problem`

The change does what the request asks, and it takes no easy way out. `.rule-review/request.md` has the text of the pull request, with the words of the person who asked in the section `## Request`, and the text of each issue that it names. `.rule-review/removed.md` lists what the diff deletes or skips. Report a change that does one of these things:

- It deletes, empties, or turns off the thing that the request asks to fix.
- It hides the fault. For example, it catches an error and continues with no sign of it, or it gives a default value in place of the error.
- It deletes, skips, or loosens a test that shows the fault, or a test of the thing that the request asks to fix.
- It makes a limit, a tolerance, a time limit, or a number of tries larger, and the cause stays.
- It handles only the one case of the report, for example one shape or one size, and the other cases keep the fault.
- The pull request says that the fault is fixed, and nothing shows it. There is no test that fails without the change, no measurement, and no statement that the proof is still open.

These changes are not a break:

- A removal that the request asks for.
- The removal of code that has no caller after the change.
- The removal of a test that a different rule forbids.
- A larger limit with a measurement that shows that the limit is the cause.

A reason in the section `## Removed` is not a proof. Compare it with the diff. If a change also breaks `no-skipped-checks`, report only `fix-the-real-problem`.

The program `tools/removals.py` finds each deleted function, each deleted test, each lost assertion, and each new skip. The check stops with no review if the pull request has no section `## Request`, or if an item has no reason in `## Removed`.

## Code

### `reuse-shared-code`

Each computed fact has one function, and all the code calls it. A diff breaks the rule if it:

- writes a second copy of a computation that a function of the library, of `std`, or of `lib/shim` already does (search for it).
- calls a narrow function where the shared function covers all the cases.
- writes a second constant for the same fact, for example a tolerance that `lib/tolerance.blood` has.
- adds a switch, a flag, or an `if` that lets one caller skip a shared rule or a shared check.

The rule is about code and values that occur two times. A value that Blood and the C++ shim both need goes through the call, or each side has a comment of one line that names the other file.

### `code-comments`

A name tells what the code does. A diff breaks the rule if it adds or changes one of these comments:

- a comment that tells what the code does, or that repeats the name of the function, the type, or the variable in words.
- a comment where a better name would do the work. Say which name to give in its place.
- a placeholder comment such as `// ... rest of code`, `// added X`, `// new`, or `// changed`.
- a comment that tells the history of the edit or a past design.
- a comment in a test that tells the steps or the intent of the test. The name of the test tells the intent.

These comments stay:

- the `///` text of a definition that gives a fact that the signature does not give, for example a unit, a limit, an order, or an error case.
- the reason for a workaround, for example a fault of OCCT that the code must go around.
- a docstring that a program prints as its help, a tool directive, and a license header.

### `no-files-in-part-code`

A function that makes a part needs only the service `Kernel`. It can not read the disk or call native code. A public function that uses a file takes its bytes and not its path, and a function that makes a file gives its bytes.

Source: `README.md` ("Example").

### `native-libraries-agree`

If a diff changes how `container/native.Dockerfile` compiles OCCT, Manifold, or FreeType, it also changes `container/native.sha256` to the published file. A change that does not agree makes each checkout compile the libraries.

Source: `README.md` ("Set up").

## Tests

### `tests-ship-with-logic`

A change of logic comes with a test that fails without the change. In Blood, the test is in the same file as its code. It examines one behavior, and its name tells the behavior.

Source: `README.md` ("Test").

### `tests-self-contained`

A test reads only files that git tracks, the native libraries of `container/native.sh`, or files that it writes in a temporary folder. It uses no network. Do not add a condition that makes a test pass when a file is missing.

### `tests-test-the-system`

A test gets its expected value from geometry or from the input, and not from a copy of the code that it tests. Do not add a test that only checks that a value is what the code sets it to. Do not add a test that compares the result with the result of an older version.

### `no-skipped-checks`

Do not weaken a check to make it pass. This includes `--no-verify`, a new skip with no good reason, a deleted assertion, a larger tolerance in an assertion, and a lint suppression with no reason.

## Process and text

### `docs-in-the-same-change`

A change of a public function also changes its page in `docs`. A change of a command, a folder, a check, or a set-up step also changes `README.md`. `tools/docs.py` compares the signatures and the links, so look at the text: the parameters, the errors, the limits, and the example.

Source: `README.md` ("Test").

### `ste-for-human-text`

Comments, help texts, error messages, documents, and names of tests use ASD-STE100 Simplified Technical English. Use the active voice and simple tenses. Do not use an "-ing" form as a verb. Use a maximum of 25 words in a sentence, and one word for one meaning. Report only a clear break in new text, and not a detail of style.

### `secrets-stay-secret`

This repository is public. Do not commit a secret, a token, a `.env` file, `.claude/settings.local.json`, a private address, or the path of a home folder. A workflow reads a secret only from `${{ secrets.* }}`.
