#include "battle/background/BackgroundBase.hpp"
#include "ui/scene/Title.hpp"
#include <vector>
extern "C" __declspec(dllimport) int __cdecl wsprintfA(char *, const char *, ...);
namespace th105 {
void BackgroundBase::initialize_common(int background_id, int variant)
{
    char path[260];
    tile_texture_handles.assign(30, 0);
    tile_sprites.assign(30, CEffectSprite());
    for (int i = 0; i < 30; ++i) {
        const int col = (i % 6) * 256;
        const int row = (i / 6) * 256;
        wsprintfA(path, "data/background/BG%02d/0000_%02d.bmp", background_id, i);
        tile_texture_handles[i] = g_title_resource_manager.load_texture(path, 0, 0);
        if (tile_texture_handles[i].value != 0) {
            tile_sprites[i].set_texture_options(
                    tile_texture_handles[i].value, 0, 0, 256, 256,
                    700 - col,
                    variant - row + 860);
        }
    }
}
}
