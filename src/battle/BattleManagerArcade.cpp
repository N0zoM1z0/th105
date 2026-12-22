#include "BattleManagerArcade.hpp"
#include "battle/info/InfoManager.hpp"
#include "../ui/scene/SceneTransitionState.hpp"
#include "../audio/BgmTransition.hpp"
#include "BattleController.hpp"
#include "BattleObjectManagerRuntime.hpp"
#include "battle/effects/BattleEnvironment.hpp"
#include "GameMode.hpp"
#include "battle/fighter/FighterPhaseContext.hpp"

template __declspec(noinline) std::list<int>::iterator std::list<int>::erase(std::list<int>::iterator);

namespace th105 {



extern "C" const char arcade_bgm_path_format[];
extern "C" void __cdecl load_bgm_source(const char *path);
extern "C" __declspec(dllimport) int __cdecl wsprintfA(
    char *buffer, const char *format, ...);

void CBattleManagerArcade::start_next_opponent()
{
    char path[260];
    MatchSetup *setup = get_match_setup();

    g_battle_object_manager->reset_render_state();
    change_stage(setup->stage, 0);
    wsprintfA(path, arcade_bgm_path_format, setup->bgm_id);
    load_bgm_source(path);

    g_fighter_phase_context->retire_slot(1);
    g_fighter_phase_context->swap_slots(1, 2);
    round_intro_index = 0;
    initialize_fighter_pair();
    ++arcade_progress.match_number;

    std::list<int> &list = arcade_progress.pending_opponents;
    list.erase(list.begin());
}

int CBattleManagerArcade::run_info_phase_pipeline()
{
    ArcadeOpponentProgress &progress = arcade_progress;
    if (progress.opponent_swap_pending != 0) {
        if (static_cast<unsigned char>(is_scene_fade_in_progress()) != 0)
            return BattleFrameContinue;
        if (get_async_scene_load_request() != 0)
            return BattleFrameContinue;

        start_next_opponent();
        start_scene_fade_out(0xff000000u, 60);
        progress.opponent_swap_pending = 0;
        return BattleFrameContinue;
    }

    update_battle_input();
    clear_fighter_input(this);

    if (g_info_manager->slide_progress < 30) {
        g_info_manager->slide_progress += 1;
    }

    if (win_quote_scenario.update() <= 0) {
        if (!progress.pending_opponents.empty() &&
            fighters[0]->lost_match == 0) {
            fade_bgm(1000, 0);
            start_scene_fade_in(0xff000000u, 60);
            progress.opponent_swap_pending = 1;
        } else {
            enter_battle_phase(BattlePhaseEndMenu);
        }
    }

    run_fighter_action_phase();
    run_fighter_physics_phase();
    finish_frame();
    return BattleFrameContinue;
}

} // namespace th105
