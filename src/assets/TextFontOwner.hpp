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
struct TextFontGradient {
    unsigned char top_red, bottom_red;
    unsigned char top_green, bottom_green;
    unsigned char top_blue, bottom_blue;
};

struct TextFontConfig128 {
    char face_name[256];
    TextFontGradient gradient;
    int height;
    int weight;
    unsigned char italic;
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
        italic = 0;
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
        strcpy_s(face_name, sizeof(face_name), face);
    }
    void set_gradient(unsigned char top_red, unsigned char top_green, unsigned char top_blue,
                      unsigned char bottom_red, unsigned char bottom_green, unsigned char bottom_blue)
    {
        gradient.top_red = top_red;
        gradient.top_green = top_green;
        gradient.top_blue = top_blue;
        gradient.bottom_red = bottom_red;
        gradient.bottom_green = bottom_green;
        gradient.bottom_blue = bottom_blue;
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
    TextFontConfig128 config;
    TextFontPosition pen_position;
    int font_ascent;
    unsigned *draw_pixels;
    unsigned *output_pixels;
    unsigned surface_height;
    unsigned surface_width;
    int surface_pitch_dwords;
    unsigned *active_color_rows;
    unsigned *base_color_rows;
    std::list<unsigned *> markup_color_rows;
    unsigned solid_rgb;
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
    void configure(const TextFontConfig128 *settings);
    void render_text(const char *text, unsigned *width_out, unsigned *height_out);
};

typedef char PositionSize[sizeof(TextFontPosition) == 8 ? 1 : -1];
typedef char PositionYOffset[offsetof(TextFontPosition, y) == 4 ? 1 : -1];
typedef char FontGradientLayout[
    sizeof(TextFontGradient) == 6 &&
    offsetof(TextFontGradient, bottom_red) == 1 &&
    offsetof(TextFontGradient, top_green) == 2 &&
    offsetof(TextFontGradient, bottom_green) == 3 &&
    offsetof(TextFontGradient, top_blue) == 4 &&
    offsetof(TextFontGradient, bottom_blue) == 5 ? 1 : -1];
typedef char FontConfigLayout[
    sizeof(TextFontConfig128) == 0x128 &&
    offsetof(TextFontConfig128, face_name) == 0x000 &&
    offsetof(TextFontConfig128, gradient) == 0x100 &&
    offsetof(TextFontConfig128, height) == 0x108 &&
    offsetof(TextFontConfig128, italic) == 0x110 ? 1 : -1];
typedef char OwnerSize[sizeof(TextFontOwner194) == 0x194 ? 1 : -1];
typedef char FontGdiOffsets[
    offsetof(TextFontOwner194, render_dc) == 0x000 &&
    offsetof(TextFontOwner194, render_font) == 0x004 &&
    offsetof(TextFontOwner194, previous_font) == 0x008 ? 1 : -1];
typedef char ConfigOffset[offsetof(TextFontOwner194, config) == 0x00c ? 1 : -1];
typedef char PenPositionOffset[offsetof(TextFontOwner194, pen_position) == 0x134 ? 1 : -1];
typedef char RubyStartOffset[offsetof(TextFontOwner194, ruby_start) == 0x18c ? 1 : -1];
typedef char FontColorOffsets[
    offsetof(TextFontOwner194, active_color_rows) == 0x154 &&
    offsetof(TextFontOwner194, base_color_rows) == 0x158 &&
    offsetof(TextFontOwner194, markup_color_rows) == 0x15c &&
    offsetof(TextFontOwner194, solid_rgb) == 0x168 ? 1 : -1];
typedef char RubyAnnotationOffset[offsetof(TextFontOwner194, ruby_annotation) == 0x170 ? 1 : -1];
typedef char RubyOpenOffset[offsetof(TextFontOwner194, ruby_open) == 0x16d ? 1 : -1];
typedef char TextFontAccentOffset[
    offsetof(TextFontOwner194, accent) == 0x16c ? 1 : -1];
typedef char TextFontSurfaceOffsets[
    offsetof(TextFontOwner194, draw_pixels) == 0x140 &&
    offsetof(TextFontOwner194, output_pixels) == 0x144 &&
    offsetof(TextFontOwner194, surface_height) == 0x148 &&
    offsetof(TextFontOwner194, surface_width) == 0x14c &&
    offsetof(TextFontOwner194, surface_pitch_dwords) == 0x150 ? 1 : -1];
}
