#include "engine/SceneBase.hpp"
#include "ui/Fade.hpp"
#include "ui/Opening.hpp"
#include "ui/Ending.hpp"
#include "battle/BattlePhaseBlock.hpp"
#include "ui/LoadingWatch.hpp"
#include "ui/Title.hpp"
#include "ui/Tile.hpp"
#include "input/MenuInputRuntime.hpp"

#include <deque>

namespace th105 {

unsigned char __cdecl start_async_engine_scene_load(int scene);
int __cdecl get_async_scene_load_request();

extern "C" const char ending_staffroll_path[];
void Ending::on_scene_enter(int)
{
    g_battle_phase_block->load_story_ending_page();
    cluster_04.register_builtin_commands();
    cluster_04.load_script(ending_staffroll_path);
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
    cluster_04.flag_91 = 1;
    cluster_04.flag_90 = 0;
    cluster_04.flag_92 = 0;
    cluster_04.ending_alpha_93 = 0;
}

CLoadingWatch::CLoadingWatch()
{
    unsigned loaded;
    texture_04.value = *g_title_resource_manager.load_texture(
        &loaded, "data/scene/logo/0002.bmp", 0, 0);
    sprite_08.set_texture(texture_04, 0, 0, 128, 32);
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
    cluster_08.register_builtin_commands();
    cluster_08.load_script("data/scene/opening/opening.txt");
    active_9c = 1;
}

int Opening::update()
{
    if (cluster_08.update_451400()) {
        return (get_combined_menu_input_counters()[2] - 1) ? 1 : 2;
    }
    fade_04->color_04 = 0xFFFFFF;
    return 2;
}
