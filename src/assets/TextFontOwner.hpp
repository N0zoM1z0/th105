#pragma once

// One native font/configuration class for observed lifecycle and rendering.
// Original nominal spelling and TU partition remain unknown.
#include <list>
#include <string>
#include <string.h>
#include <stddef.h>

namespace th105 {
struct TextFontConfig128 {
    char face_000[256];
    unsigned char colors_100[6];
    int height_108;
    int weight_10c;
    unsigned char italic_110;
    unsigned char outline_111;
    unsigned char wrap_112;
    int unknown_114;
    int origin_x_118;
    int origin_y_11c;
    int spacing_x_120;
    int spacing_y_124;

    TextFontConfig128()
    {
        weight_10c = 400;
        italic_110 = 0;
        outline_111 = 0;
        wrap_112 = 0;
        spacing_x_120 = 0;
        spacing_y_124 = 0;
        origin_x_118 = 0;
        origin_y_11c = 0;
        unknown_114 = 100000;
    }
    void set_face(const char *face)
    {
        strcpy_s(face_000, 256, face);
    }
    void set_colors(unsigned char r0, unsigned char g0, unsigned char b0,
                    unsigned char r1, unsigned char g1, unsigned char b1)
    {
        colors_100[0] = r0;
        colors_100[2] = g0;
        colors_100[4] = b0;
        colors_100[1] = r1;
        colors_100[3] = g1;
        colors_100[5] = b1;
    }
    void set_origin(int x, int y)
    {
        origin_x_118 = x;
        origin_y_11c = y;
    }
    void set_spacing(int x, int y)
    {
        spacing_x_120 = x;
        spacing_y_124 = y;
    }
};
struct TextFontPosition { int x, y; };

struct TextFontOwner194 {
    void *dc_000;
    void *font_004;
    void *old_font_008;
    TextFontConfig128 config_00c;
    TextFontPosition cursor_134;
    int font_ascent_13c;
    void *surface_base_140;
    void *surface_cursor_144;
    unsigned surface_height_148;
    unsigned surface_width_14c;
    int surface_pitch_dwords_150;
    unsigned *active_color_154;
    unsigned *base_color_158;
    std::list<unsigned *> temporary_colors_15c;
    unsigned fallback_color_168;
    unsigned char accent_16c;
    unsigned char unknown_flag_16d;
    std::string text_170;
    TextFontPosition saved_18c;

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
typedef char ConfigOffset[offsetof(TextFontOwner194, config_00c) == 0x00c ? 1 : -1];
typedef char CursorOffset[offsetof(TextFontOwner194, cursor_134) == 0x134 ? 1 : -1];
typedef char SavedPositionOffset[offsetof(TextFontOwner194, saved_18c) == 0x18c ? 1 : -1];
typedef char ListOffset[offsetof(TextFontOwner194, temporary_colors_15c) == 0x15c ? 1 : -1];
typedef char TextOffset[offsetof(TextFontOwner194, text_170) == 0x170 ? 1 : -1];
}
