#pragma once

class CNumber;
namespace th105 {
void __stdcall render_bound(CNumber *number, float x, float y);
void __stdcall render_floating(CNumber *number, float value, float x, float y, int integer_digits,
                               int fractional_digits, char show_positive_sign);
} // namespace th105
