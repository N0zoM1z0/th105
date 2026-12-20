#pragma once

// One native font/configuration class for observed lifecycle and rendering.
// Original nominal spelling and TU partition remain unknown.
#include <list>
#include <string>
#include <string.h>
#include <stddef.h>

struct HDC__;
struct HFONT__;

namespace th105 {
struct TextFontConfig128 {
    char face_000[256];
    unsigned char colors[6];
    int height_108;
    int weight;
    unsigned char italic_110;
    unsigned char outline;
    unsigned char wrap;
    int unknown_114;
    int origin_x;
    int origin_y;
    int spacing_x;
    int spacing_y;

    TextFontConfig128()
    {
        weight = 400;
        italic_110 = 0;
        outline = 0;
        wrap = 0;
        spacing_x = 0;
        spacing_y = 0;
        origin_x = 0;
        origin_y = 0;
        unknown_114 = 100000;
    }
    void set_face(const char *face)
    {
        strcpy_s(face_000, 256, face);
    }
    void set_colors(unsigned char r0, unsigned char g0, unsigned char b0,
                    unsigned char r1, unsigned char g1, unsigned char b1)
    {
        colors[0] = r0;
        colors[2] = g0;
        colors[4] = b0;
        colors[1] = r1;
        colors[3] = g1;
        colors[5] = b1;
    }
    void set_origin(int x, int y)
    {
        origin_x = x;
        origin_y = y;
    }
    void set_spacing(int x, int y)
    {
        spacing_x = x;
        spacing_y = y;
    }
};
struct TextFontPosition { int x, y; };

struct TextFontOwner194 {
    HDC__ *render_dc;
    HFONT__ *render_font;
    HFONT__ *previous_font;
    TextFontConfig128 config_00c;
    TextFontPosition pen_position;
    int font_ascent;
    void *surface_base;
    void *surface_cursor;
    unsigned surface_height;
    unsigned surface_width;
    int surface_pitch_dwords;
    unsigned *active_color;
    unsigned *base_color;
    std::list<unsigned *> temporary_colors;
    unsigned fallback_color;
    unsigned char accent;
    unsigned char ruby_open;
    std::string ruby_annotation;
    TextFontPosition ruby_start;

    TextFontOwner194();
#if defined(TH105_FONT_MARKUP_PROVIDER) || defined(TH105_FONT_MARKUP_CIL)
    // The parser sees the release-only destructor through its COFF boundary.
    __declspec(nothrow)
#endif
    ~TextFontOwner194();
    void configure(const TextFontConfig128 *config);
    void render_text(const char *text, unsigned *width_out, unsigned *height_out);
};

typedef char PositionSize[sizeof(TextFontPosition) == 8 ? 1 : -1];
typedef char PositionYOffset[offsetof(TextFontPosition, y) == 4 ? 1 : -1];
typedef char ConfigSize[sizeof(TextFontConfig128) == 0x128 ? 1 : -1];
typedef char OwnerSize[sizeof(TextFontOwner194) == 0x194 ? 1 : -1];
typedef char FontGdiOffsets[
    offsetof(TextFontOwner194, render_dc) == 0x000 &&
    offsetof(TextFontOwner194, render_font) == 0x004 &&
    offsetof(TextFontOwner194, previous_font) == 0x008 ? 1 : -1];
typedef char ConfigOffset[offsetof(TextFontOwner194, config_00c) == 0x00c ? 1 : -1];
typedef char PenPositionOffset[offsetof(TextFontOwner194, pen_position) == 0x134 ? 1 : -1];
typedef char RubyStartOffset[offsetof(TextFontOwner194, ruby_start) == 0x18c ? 1 : -1];
typedef char ListOffset[offsetof(TextFontOwner194, temporary_colors) == 0x15c ? 1 : -1];
typedef char RubyAnnotationOffset[offsetof(TextFontOwner194, ruby_annotation) == 0x170 ? 1 : -1];
typedef char RubyOpenOffset[offsetof(TextFontOwner194, ruby_open) == 0x16d ? 1 : -1];
typedef char TextFontHeightOffset[
    offsetof(TextFontOwner194, config_00c) + offsetof(TextFontConfig128, height_108) == 0x114 ? 1 : -1];
typedef char TextFontAccentOffset[
    offsetof(TextFontOwner194, accent) == 0x16c ? 1 : -1];
typedef char TextFontSurfaceOffset[
    offsetof(TextFontOwner194, surface_base) == 0x140 ? 1 : -1];
typedef char TextFontPitchOffset[
    offsetof(TextFontOwner194, surface_pitch_dwords) == 0x150 ? 1 : -1];
}
