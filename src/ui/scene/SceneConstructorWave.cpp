#include "engine/SceneBase.hpp"
#include "ui/scene/Fade.hpp"
#include "ui/scene/Opening.hpp"
#include "ui/scene/Ending.hpp"
#include "battle/BattlePhaseBlock.hpp"
#include "ui/scene/LoadingWatch.hpp"
#include "ui/scene/Title.hpp"
#include "ui/design/Tile.hpp"
#include "input/MenuInputRuntime.hpp"

#include <deque>

namespace th105 {

unsigned char __cdecl start_async_engine_scene_load(int scene);
int __cdecl get_async_scene_load_request();

extern "C" const char ending_staffroll_path[];
void Ending::on_scene_enter(int)
{
    g_battle_phase_block->load_story_ending_page();
    cluster.register_builtin_commands();
    cluster.load_script(ending_staffroll_path);
}

class NetworkSessionSceneControl {
public:
    virtual void slot_00();
    virtual void slot_04();
    virtual void slot_08();
    virtual void slot_0c();
    virtual void slot_10();
    virtual void slot_14();
    virtual void slot_18();
    virtual void slot_1c();
    virtual void slot_20();
    virtual void slot_24();
    virtual void slot_28();
    virtual void request_scene(int scene);
};

NetworkSessionSceneControl *__cdecl get_network_session();

Ending::Ending()
{
    cluster.flag_91 = 1;
    cluster.flag_90 = 0;
    cluster.flag_92 = 0;
    cluster.ending_alpha = 0;
}

CLoadingWatch::CLoadingWatch()
{
    unsigned loaded;
    texture.value = *g_title_resource_manager.load_texture(
        &loaded, "data/scene/logo/0002.bmp", 0, 0);
    sprite_08.set_texture(texture, 0, 0, 128, 32);
    state_a0 = 0;
    get_network_session()->request_scene(3);
}

typedef char DesignTextureHandle_size[sizeof(DesignTextureHandle) == 4 ? 1 : -1];
typedef char CSprite_size[sizeof(CSprite) == 0x94 ? 1 : -1];
typedef char CEffectSprite_size[sizeof(CEffectSprite) == 0xE8 ? 1 : -1];
typedef char CTile_size[sizeof(CTile) == 0xA4 ? 1 : -1];

} // namespace th105

Opening::Opening()
{
    cluster.register_builtin_commands();
    cluster.load_script("data/scene/opening/opening.txt");
    active = 1;
}

int Opening::update()
{
    if (cluster.update_451400()) {
        return (th105::get_combined_menu_input_counters()[2] - 1) ? 1 : 2;
    }
    fade->color = 0xFFFFFF;
    return 2;
}
