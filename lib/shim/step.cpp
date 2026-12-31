// STEP files, as bytes. Read the result with bc_bytes_len and bc_take_bytes.
#include "ctx.hpp"

#include <Interface_Static.hxx>
#include <Quantity_Color.hxx>
#include <STEPCAFControl_Writer.hxx>
#include <STEPControl_Reader.hxx>
#include <STEPControl_Writer.hxx>
#include <TCollection_ExtendedString.hxx>
#include <TDataStd_Name.hxx>
#include <TDocStd_Document.hxx>
#include <TPrsStd_DriverTable.hxx>
#include <XCAFApp_Application.hxx>
#include <XCAFDoc_ColorTool.hxx>
#include <XCAFDoc_DocumentTool.hxx>
#include <XCAFDoc_ShapeTool.hxx>

#include <mutex>
#include <sstream>

// OCCT keeps the STEP settings and the open documents in global variables, so only one STEP file is made or read at a time.
static std::mutex step_lock;

// The memory checker has these functions. In a program with no memory checker they are null.
extern "C" __attribute__((weak)) void __lsan_disable();
extern "C" __attribute__((weak)) void __lsan_enable();

// OCCT does not free some memory. The memory checker must not report it, so this object is only around one call of OCCT.
struct OcctKeepsMemory {
    OcctKeepsMemory() { if (__lsan_disable) __lsan_disable(); }
    ~OcctKeepsMemory() { if (__lsan_enable) __lsan_enable(); }
};

// OCCT makes this global object with the first document, and never frees it.
static void make_driver_table() {
    static const bool made = [] {
        OcctKeepsMemory keeps;
        TPrsStd_DriverTable::Get();
        return true;
    }();
    (void)made;
}

// A document for the names and the colors of an assembly. It closes itself, also after an error.
struct Document {
    occ::handle<TDocStd_Document> doc;
    Document() { make_driver_table(); XCAFApp_Application::GetApplication()->NewDocument("MDTV-XCAF", doc); }
    ~Document() { XCAFApp_Application::GetApplication()->Close(doc); }
};

extern "C" {
int32_t bc_step(void *p, uint32_t a) {
    return guard(p, [&](Ctx *c) {
        std::lock_guard<std::mutex> lock(step_lock);
        STEPControl_Writer w;
        if (w.Transfer(at(c, a), STEPControl_AsIs) != IFSelect_RetDone) throw std::runtime_error("the STEP transfer failed");
        std::ostringstream s;
        if (w.WriteStream(s) != IFSelect_RetDone) throw std::runtime_error("the STEP file is not complete");
        c->bytes = s.str();
        return OK;
    });
}

// An assembly with names and colors. `names` has the names one after the other: the assembly first, then the parts, and
// `sizes` has their lengths. `rgb` has three numbers from 0 to 1 for each part, or a negative number for no color.
int32_t bc_step_assembly(void *p, const uint32_t *ids, uint64_t n, const char *names, const uint64_t *sizes, const double *rgb) {
    return guard(p, [&](Ctx *c) {
        auto next = [&]() {
            std::string s(names, *sizes);
            names += *sizes++;
            return TCollection_ExtendedString(s.c_str(), true);
        };
        std::lock_guard<std::mutex> lock(step_lock);
        Document open;
        const occ::handle<TDocStd_Document> &doc = open.doc;
        occ::handle<XCAFDoc_ShapeTool> shapes = XCAFDoc_DocumentTool::ShapeTool(doc->Main());
        occ::handle<XCAFDoc_ColorTool> colors = XCAFDoc_DocumentTool::ColorTool(doc->Main());
        TDF_Label top = shapes->NewShape();
        TDataStd_Name::Set(top, next());
        for (uint64_t i = 0; i < n; i++) {
            const TCollection_ExtendedString name = next();
            TDF_Label label = shapes->AddShape(at(c, ids[i]), false);
            TDataStd_Name::Set(label, name);
            if (rgb[3 * i] >= 0)
                colors->SetColor(label, Quantity_Color(rgb[3 * i], rgb[3 * i + 1], rgb[3 * i + 2], Quantity_TOC_sRGB),
                                 XCAFDoc_ColorSurf);
            TDataStd_Name::Set(shapes->AddComponent(top, label, TopLoc_Location()), name);
        }
        shapes->UpdateAssemblies();
        STEPCAFControl_Writer w;
        Interface_Static::SetCVal("write.step.schema", "AP214IS");
        w.SetColorMode(true);
        w.SetNameMode(true);
        std::ostringstream s;
        if (!w.Transfer(doc, STEPControl_AsIs) || w.WriteStream(s) != IFSelect_RetDone)
            throw std::runtime_error("the STEP assembly failed");
        c->bytes = s.str();
        return OK;
    });
}

// Read the solids of a STEP file. OCCT changes the unit of the file to mm.
int32_t bc_read_step(void *p, const uint8_t *data, uint64_t n, uint32_t *out) {
    return guard(p, [&](Ctx *c) {
        std::lock_guard<std::mutex> lock(step_lock);
        std::istringstream s(std::string((const char *)data, n));
        STEPControl_Reader r;
        const IFSelect_ReturnStatus status = [&] {
            OcctKeepsMemory keeps;    // the parser does not free the words of a wrong file, about 100 bytes
            return r.ReadStream("step", s);
        }();
        if (status != IFSelect_RetDone) throw std::runtime_error("the text is not a STEP file");
        r.TransferRoots();
        const TopoDS_Shape shape = r.OneShape();
        if (shape.IsNull() || explore(shape, TopAbs_SOLID).empty()) throw std::runtime_error("the STEP file has no solid");
        return put(c, shape, out);
    });
}
}
