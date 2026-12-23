// Keep bitmap upload and the public texture loader in the same LTCG input.
#include "assets/CBitmapDataRuntime.cpp"
#include "assets/PaletteFileDispatch.cpp"
#include "assets/BitmapTextureLoading.cpp"
#define TH105_ANGLE_LOOKUPS_COFF
#include "ui/design/DesignBaseLoadLinked.cpp"
#include "assets/TextureLoaderRuntime.hpp"
#undef TH105_ANGLE_LOOKUPS_COFF

namespace th105 {

int g_bitmap_texture_levels = 1;
int g_bitmap_texture_base_level;
PaletteData g_texture_palette;

} // namespace th105
