#pragma once

// The font and its configuration.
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

struct TextFontConfig {
    char face_name[256];
    TextFontGradient gradient;
    int height;
    int weight;
    unsigned char italic;
    unsigned char outline;
    unsigned char wrap;
    int unread_limit;
    int origin_x;
    int origin_y;
    int spacing_x;
    int spacing_y;

    TextFontConfig()
    {
        weight = 400;
        italic = 0;
        outline = 0;
        wrap = 0;
        spacing_x = 0;
        spacing_y = 0;
        origin_x = 0;
        origin_y = 0;
        unread_limit = 100000;
    }
    void set_face(const char *face) { strcpy_s(face_name, sizeof(face_name), face); }
    void set_gradient(unsigned char top_red, unsigned char top_green, unsigned char top_blue,
                      unsigned char bottom_red, unsigned char bottom_green,
                      unsigned char bottom_blue)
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
struct TextFontPosition {
    int x, y;
};

struct TextFontOwner {
    HDC__ *render_dc;
    HFONT__ *render_font;
    HFONT__ *previous_font;
    TextFontConfig config;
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

    TextFontOwner();
#if defined(TH105_FONT_MARKUP_PROVIDER) || defined(TH105_FONT_MARKUP_CIL)
    // The parser sees the release-only destructor through its COFF boundary.
    __declspec(nothrow)
#endif
    ~TextFontOwner();
    void configure(const TextFontConfig *settings);
    void render_text(const char *text, unsigned *width_out, unsigned *height_out);
};

typedef char PositionSize[sizeof(TextFontPosition) == 8 ? 1 : -1];
typedef char PositionYOffset[offsetof(TextFontPosition, y) == 4 ? 1 : -1];
typedef char FontGradientLayout[sizeof(TextFontGradient) == 6 &&
                                        offsetof(TextFontGradient, bottom_red) == 1 &&
                                        offsetof(TextFontGradient, top_green) == 2 &&
                                        offsetof(TextFontGradient, bottom_green) == 3 &&
                                        offsetof(TextFontGradient, top_blue) == 4 &&
                                        offsetof(TextFontGradient, bottom_blue) == 5
                                    ? 1
                                    : -1];
typedef char FontConfigLayout[sizeof(TextFontConfig) == 0x128 &&
                                      offsetof(TextFontConfig, face_name) == 0x000 &&
                                      offsetof(TextFontConfig, gradient) == 0x100 &&
                                      offsetof(TextFontConfig, height) == 0x108 &&
                                      offsetof(TextFontConfig, italic) == 0x110
                                  ? 1
                                  : -1];
typedef char OwnerSize[sizeof(TextFontOwner) == 0x194 ? 1 : -1];
typedef char FontGdiOffsets[offsetof(TextFontOwner, render_dc) == 0x000 &&
                                    offsetof(TextFontOwner, render_font) == 0x004 &&
                                    offsetof(TextFontOwner, previous_font) == 0x008
                                ? 1
                                : -1];
typedef char ConfigOffset[offsetof(TextFontOwner, config) == 0x00c ? 1 : -1];
typedef char PenPositionOffset[offsetof(TextFontOwner, pen_position) == 0x134 ? 1 : -1];
typedef char RubyStartOffset[offsetof(TextFontOwner, ruby_start) == 0x18c ? 1 : -1];
typedef char FontColorOffsets[offsetof(TextFontOwner, active_color_rows) == 0x154 &&
                                      offsetof(TextFontOwner, base_color_rows) == 0x158 &&
                                      offsetof(TextFontOwner, markup_color_rows) == 0x15c &&
                                      offsetof(TextFontOwner, solid_rgb) == 0x168
                                  ? 1
                                  : -1];
typedef char RubyAnnotationOffset[offsetof(TextFontOwner, ruby_annotation) == 0x170 ? 1 : -1];
typedef char RubyOpenOffset[offsetof(TextFontOwner, ruby_open) == 0x16d ? 1 : -1];
typedef char TextFontAccentOffset[offsetof(TextFontOwner, accent) == 0x16c ? 1 : -1];
typedef char TextFontSurfaceOffsets[offsetof(TextFontOwner, draw_pixels) == 0x140 &&
                                            offsetof(TextFontOwner, output_pixels) == 0x144 &&
                                            offsetof(TextFontOwner, surface_height) == 0x148 &&
                                            offsetof(TextFontOwner, surface_width) == 0x14c &&
                                            offsetof(TextFontOwner, surface_pitch_dwords) == 0x150
                                        ? 1
                                        : -1];
}
