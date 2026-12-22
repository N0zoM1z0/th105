#include "CNumberRuntime.hpp"

void CNumber::initialize(
    th105::DesignTextureHandle texture,
    int left,
    int top,
    int right,
    int bottom,
    int columns,
    float spacing,
    int integer_digits,
    int fractional_digits,
    int show_positive_sign)
{
    int width = right - left;
    const int height = bottom - top;
    glyph_width = static_cast<float>(width);
    glyph_spacing = spacing;
    glyph_columns = columns;
    integer_digit_count = integer_digits;
    fractional_digit_count = fractional_digits;
    positive_sign_mode = static_cast<unsigned char>(show_positive_sign);
    horizontal_scale = unread_scale = 1.0f;

    tile.set_texture_options(
        texture,
        left,
        top,
        width,
        height,
        0,
        0);
}
