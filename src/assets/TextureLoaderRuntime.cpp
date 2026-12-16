// Keep bitmap upload and the public texture loader in the same LTCG input.
#include "assets/CBitmapDataRuntime.cpp"
#include "assets/PaletteDataRuntime.cpp"
#include "assets/BitmapTextureLoading.cpp"
#include "ui/TitleResourceLoad.cpp"

namespace th105 {

int g_bitmap_texture_levels = 1;
int g_bitmap_texture_base_level;
PaletteDataView g_texture_palette;

} // namespace th105
