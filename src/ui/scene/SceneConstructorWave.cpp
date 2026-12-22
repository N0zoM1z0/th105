#include "input/InputButtonIndex.hpp"
#include "engine/SceneIds.hpp"
#include "engine/SceneBase.hpp"
#include "ui/scene/Fade.hpp"
#include "ui/scene/Opening.hpp"
#include "ui/scene/Ending.hpp"
#include "battle/BattlePhaseBlock.hpp"
#include "ui/scene/LoadingWatch.hpp"
#include "ui/scene/Title.hpp"
#include "ui/design/Tile.hpp"
#include "input/MenuInputRuntime.hpp"
#include "network/NetworkOwners.hpp"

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

CNetworkBase *get_network_session();

Ending::Ending()
{
    cluster.ending_script_active = 1;
    cluster.staff_roll_active = 0;
    cluster.ending_fade_out_requested = 0;
    cluster.ending_alpha = 0;
}

CLoadingWatch::CLoadingWatch()
{
    texture.value = g_title_resource_manager.load_texture("data/scene/logo/0002.bmp", 0, 0);
    sprite.set_texture(texture, 0, 0, 128, 32);
    load_started = 0;
    get_network_session()->set_peer_scene(SceneSelect);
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
    if (cluster.advance_timeline()) {
        return (th105::get_combined_menu_hold_counters()->buttons[th105::InputButtonA] - 1) ? th105::SceneOpening : th105::SceneTitle;
    }
    fade->tint_rgb = 0xFFFFFF;
    return th105::SceneTitle;
}
