#include "battle/BackgroundBase.hpp"
#include "ui/Title.hpp"
#include <vector>
extern "C" __declspec(dllimport) int __cdecl wsprintfA(char *, const char *, ...);
namespace th105 {
void BackgroundBase::initialize_common_4664a0(int background_id, int variant)
{
    char path[260];
    handles_a_04.assign(30, 0);
    sprites_a_14.assign(30, CEffectSprite());
    for (int i = 0; i < 30; ++i) {
        const int col = (i % 6) * 256;
        const int row = (i / 6) * 256;
        wsprintfA(path, "data/background/BG%02d/0000_%02d.bmp", background_id, i);
        unsigned loaded;
        handles_a_04[i].value = *g_title_resource_manager.load_texture(&loaded, path, 0, 0);
        if (handles_a_04[i].value != 0) {
            sprites_a_14[i].set_texture_options(
                    handles_a_04[i].value, 0, 0, 256, 256,
                    700 - col,
                    variant - row + 860);
        }
    }
}
}
