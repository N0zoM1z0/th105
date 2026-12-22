#include "engine/SceneIds.hpp"
#include "TitleScene.hpp"
#include "ui/select/UiMenuStackControl.hpp"
#include "LoadingWatch.hpp"

extern "C" void __cdecl play_bgm(const char *path);
extern "C" void __cdecl clear_network_session();
extern "C" const char title_bgm_path[];

const char title_bgm_path[] = "data/bgm/op.ogg";

namespace th105 {

float __cdecl lookup_orientation_cosine(int angle);

void CTitle::uncalled_scene_hook()
{
}

CTitle::~CTitle()
{
    g_title_resource_manager.release_title_resource_handle(background_texture.value);
    g_title_resource_manager.release_title_resource_handle(menu_item_texture.value);
    design.virtual_cleanup();
}

void CTitle::advance_menu_item_wave()
{
    ++menu_item_wave_counter;

    int offset = 0;
    float *destination = menu_item_wave_offsets;
    do {
        int phase = menu_item_wave_counter - offset;
        if (phase % 1080 > 720)
            *destination = 10.0 - lookup_orientation_cosine(phase % 360) * 10.0;
        else
            *destination = 0.0f;

        offset += 20;
        ++destination;
    } while (offset < 240);
}

void CTitle::on_scene_enter(int previous_scene)
{
    if (// 4 has no scene in the factory.
        previous_scene != 4 &&
        previous_scene != SceneSelect &&
        previous_scene != SceneSelectScenario &&
        previous_scene != SceneLoadingWatch &&
        previous_scene != SceneOpening &&
        previous_scene != SceneSelectSV &&
        previous_scene != SceneSelectCL)
        play_bgm(title_bgm_path);

    clear_network_session();
    set_menu_stack_suspended_facade(0);
}

void CTitle::on_scene_exit(int)
{
    if (has_menu_above_suspended())
        set_menu_stack_suspended_facade(1);
}

void CLoadingWatch::on_scene_enter(int previous_scene)
{
    if (previous_scene != SceneTitle)
        play_bgm(title_bgm_path);
}

} // namespace th105
