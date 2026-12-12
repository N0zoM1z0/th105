#include "CNumberRuntime.hpp"

namespace th105 {
void CNumber::initialize(
    DesignTextureHandle texture,
    int left,
    int top,
    int right,
    int bottom,
    int columns,
    float spacing,
    int reserved_a,
    int reserved_b,
    int mode)
{
    int width = right - left;
    const int height = bottom - top;
    glyph_width_04 = static_cast<float>(width);
    spacing_08 = spacing;
    columns_14 = columns;
    reserved_18 = reserved_a;
    reserved_1c = reserved_b;
    mode_20 = static_cast<unsigned char>(mode);
    scale_0c = secondary_scale_10 = 1.0f;

    tile_28.set_texture_options(
        texture,
        left,
        top,
        width,
        height,
        0,
        0);
}


} // namespace th105
