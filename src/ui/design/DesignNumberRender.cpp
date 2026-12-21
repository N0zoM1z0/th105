#include "engine/RenderModeManager.hpp"
#include "ui/design/TextureHandleRuntime.cpp"
#pragma float_control(precise, on)
#pragma fenv_access(on)
// JP1.06a CDesignNumber render callers and CNumber value dispatch.
// Complete source visibility is needed for the private EAX/ESI entries.
// Four complete exact bodies in the genuine linked provider context.
#include "DesignObjects.hpp"
#include <math.h>
#include <stddef.h>

#pragma float_control(except, off, push)

namespace th105 {
// Ordinary unexported definitions let VC8 choose the private calling protocol.
void __stdcall render_floating(CNumber *number, float value,
    float x, float y, int integer_digits, int fractional_digits, char show_positive_sign);
void __stdcall render_bound(CNumber *number, float x, float y);

} // namespace th105

void CDesignNumber::render()
{
    if (enabled)
        th105::render_bound(&number, position_x + origin_x, position_y + origin_y);
}
void CDesignNumber::render_offset(float x, float y)
{
    if (enabled)
        th105::render_bound(&number, position_x + origin_x + x, position_y + origin_y + y);
}

namespace th105 {

void __stdcall render_bound(CNumber *number, float x, float y)
{
    if (number->fractional_digit_count != 0)
        render_floating(number, number->value_source->get_floating(), x, y,
            number->integer_digit_count, number->fractional_digit_count,
            number->positive_sign_mode);
    else
        number->render(number->value_source->get_integer(), x, y,
            number->integer_digit_count, number->positive_sign_mode);
}

// The target retains EBP. Keeping a real frame here also keeps both digit
// counts on the stack, matching the independently observed caller ABI.
// The real linked provider/CRT context naturally supplies its 64-byte alignment.
#pragma optimize("y", off)
void __stdcall render_floating(CNumber *number, float value,
    float x, float y, int integer_digits, int fractional_digits, char show_positive_sign)
{
    // As in the integer draw, add the sign to the left of the digits.
    char sign_code;
    if (value < 0) {
        value = -value;
        sign_code = 2;
    } else {
        sign_code = show_positive_sign != 0;
    }
    int integer_part = static_cast<int>(value);
    float current_x = x - number->horizontal_scale * number->glyph_width;
    if (fractional_digits > 0) {
        int multiplier = 1;
        for (int i = 0; i < fractional_digits; ++i)
            multiplier *= 10;
        int fraction = static_cast<int>(fmod(static_cast<double>(value), 1.0) * multiplier);
        do {
            int glyph = fraction % 10;
            number->tile.render(current_x, y,
                glyph % number->glyph_columns, glyph / number->glyph_columns);
            fraction /= 10;
            --fractional_digits;
            current_x -= (number->glyph_width + number->glyph_spacing) * number->horizontal_scale;
        } while (fractional_digits > 0);
        current_x += (1.0f - 0.33f) *
            ((number->glyph_width + number->glyph_spacing) * number->horizontal_scale);
        const int decimal_point_glyph = 12;
        number->tile.render(current_x, y,
            decimal_point_glyph % number->glyph_columns,
            decimal_point_glyph / number->glyph_columns);
        current_x -= (number->glyph_width + number->glyph_spacing) * number->horizontal_scale;
    }
    if (integer_digits > 0) {
        do {
            int glyph = integer_part % 10;
            number->tile.render(current_x, y,
                glyph % number->glyph_columns, glyph / number->glyph_columns);
            integer_part /= 10;
            --integer_digits;
            current_x -= (number->glyph_width + number->glyph_spacing) * number->horizontal_scale;
        } while (integer_digits > 0);
    } else {
        while (integer_part >= 0) {
            int glyph = integer_part % 10;
            number->tile.render(current_x, y,
                glyph % number->glyph_columns, glyph / number->glyph_columns);
            if (integer_part < 10)
                integer_part = -1;
            else
                integer_part /= 10;
            current_x -= (number->glyph_width + number->glyph_spacing) * number->horizontal_scale;
        }
    }
    if (sign_code != 0) {
        int glyph = sign_code + 9;
        number->tile.render(current_x, y,
            glyph % number->glyph_columns, glyph / number->glyph_columns);
    }
}

#pragma optimize("y", on)

typedef char NumberViewSize[sizeof(CNumber) == 0xcc ? 1 : -1];
typedef char NumberDesignBaseSize[sizeof(CDesignObjectBase) == 0x18 ? 1 : -1];
typedef char NumberDesignSize[sizeof(CDesignNumber) == 0xe4 ? 1 : -1];
typedef char NumberMemberOffset[offsetof(CDesignNumber, number) == 0x18 ? 1 : -1];
} // namespace th105

#pragma float_control(pop)

#include "DesignNumberRenderProviders.cpp"

#ifndef TH105_ANGLE_LOOKUPS_COFF
#include "engine/AngleLookup.cpp"
#endif
