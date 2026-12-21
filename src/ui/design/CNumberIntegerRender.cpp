#pragma once

#include "CNumberRuntime.hpp"

void CNumber::render(
    int value,
    float x,
    float y,
    int digits,
    char show_positive_sign)
{
    // The atlas stores + and - immediately after digit 9.
    char sign_code;
    if (value < 0) {
        value = -value;
        sign_code = 2;
    } else {
        sign_code = show_positive_sign != 0;
    }

    // Keeping this as a source local (rather than mutating x) lets VC8 reuse
    // the dead value-argument slot exactly as the shipped body does.
    float current_x = x - horizontal_scale * glyph_width;
    if (digits > 0) {
        do {
            int glyph = value % 10;
            tile.render(
                current_x, y, glyph % glyph_columns, glyph / glyph_columns);
            --digits;
            value /= 10;
            current_x -= (glyph_spacing + glyph_width) * horizontal_scale;
        } while (digits > 0);
    } else {
        while (value >= 0) {
            int glyph = value % 10;
            tile.render(
                current_x, y, glyph % glyph_columns, glyph / glyph_columns);
            if (value < 10)
                value = -1;
            else
                value /= 10;
            current_x -= (glyph_spacing + glyph_width) * horizontal_scale;
        }
    }

    if (sign_code != 0) {
        int glyph = sign_code + 9;
        tile.render(
            current_x, y, glyph % glyph_columns, glyph / glyph_columns);
    }
}
