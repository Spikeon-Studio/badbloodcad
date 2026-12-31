// The outlines of a text in a font.
#include "ctx.hpp"

#include <ft2build.h>
#include FT_FREETYPE_H
#include FT_OUTLINE_H

#include <cstdio>
#include <memory>

enum { MOVE = 0, LINE = 1, QUADRATIC = 2, CUBIC = 3 };

struct Pen {
    std::vector<double> *out;
    double x;    // the position of the character
    void add(const FT_Vector *p) {
        out->push_back(x + (double)p->x);
        out->push_back((double)p->y);
    }
};

static int to_move(const FT_Vector *p, void *pen) {
    ((Pen *)pen)->out->push_back(MOVE);
    ((Pen *)pen)->add(p);
    return 0;
}

static int to_line(const FT_Vector *p, void *pen) {
    ((Pen *)pen)->out->push_back(LINE);
    ((Pen *)pen)->add(p);
    return 0;
}

static int to_quadratic(const FT_Vector *a, const FT_Vector *p, void *pen) {
    ((Pen *)pen)->out->push_back(QUADRATIC);
    ((Pen *)pen)->add(a);
    ((Pen *)pen)->add(p);
    return 0;
}

static int to_cubic(const FT_Vector *a, const FT_Vector *b, const FT_Vector *p, void *pen) {
    ((Pen *)pen)->out->push_back(CUBIC);
    ((Pen *)pen)->add(a);
    ((Pen *)pen)->add(b);
    ((Pen *)pen)->add(p);
    return 0;
}

static void check(FT_Error e, const char *what) {
    if (!e) return;
    char text[120];
    snprintf(text, sizeof text, "%s (FreeType error %d)", what, (int)e);
    throw std::runtime_error(text);
}

// The outlines of the n characters, one after the other on the line y = 0, in the units of the font. `take_arrays` gives the
// numbers: 0 x y (start an outline), 1 x y (a line), 2 and two points (a quadratic curve), 3 and three points (a cubic curve).
// `em`: the number of units for the size of the font.
extern "C" int32_t bc_text(void *p, const uint8_t *font, uint64_t bytes, const uint32_t *letters, uint64_t n, uint32_t *em) {
    return guard(p, [&](Ctx *c) {
        c->points.clear();
        c->index.clear();
        FT_Library library;
        check(FT_Init_FreeType(&library), "FreeType did not start");
        std::unique_ptr<FT_LibraryRec_, decltype(&FT_Done_FreeType)> keep(library, FT_Done_FreeType);
        FT_Face face;
        check(FT_New_Memory_Face(library, font, (FT_Long)bytes, 0, &face), "the bytes are not a font");
        // the library also removes the font
        if (!FT_IS_SCALABLE(face) || !face->units_per_EM) throw std::runtime_error("the font has no outlines");
        *em = face->units_per_EM;
        FT_Outline_Funcs f = {to_move, to_line, to_quadratic, to_cubic, 0, 0};
        Pen pen = {&c->points, 0};
        for (uint64_t i = 0; i < n; i++) {
            const FT_UInt glyph = FT_Get_Char_Index(face, letters[i]);
            if (!glyph) {
                char text[60];
                snprintf(text, sizeof text, "the font has no character U+%04X", (unsigned)letters[i]);
                throw std::runtime_error(text);
            }
            check(FT_Load_Glyph(face, glyph, FT_LOAD_NO_SCALE | FT_LOAD_NO_HINTING), "a character is not correct");
            if (face->glyph->format != FT_GLYPH_FORMAT_OUTLINE) throw std::runtime_error("the font has no outlines");
            check(FT_Outline_Decompose(&face->glyph->outline, &f, &pen), "an outline is not correct");
            pen.x += (double)face->glyph->metrics.horiAdvance;
        }
        return (int32_t)OK;
    });
}
