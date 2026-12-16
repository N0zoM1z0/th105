#pragma once

namespace th105 {

// Win32 FIXED / MAT2 used by GetGlyphOutlineA.
struct Fixed16_16 {
    unsigned short fractional;
    short value;
};

struct GlyphTransform {
    Fixed16_16 eM11;
    Fixed16_16 eM12;
    Fixed16_16 eM21;
    Fixed16_16 eM22;
};

typedef char GlyphTransformSize[sizeof(GlyphTransform) == 16 ? 1 : -1];

extern GlyphTransform g_text_glyph_transform;
extern GlyphTransform g_text_accent_transform;

} // namespace th105
