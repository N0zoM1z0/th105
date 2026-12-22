#include "battle/BattleManagerStory.hpp"
#include "battle/CardRewards.hpp"
#include "battle/GameMode.hpp"
#include "battle/SharedBattleRuntime.hpp"
#include "battle/info/InfoManager.hpp"
#include "characters/Character.hpp"
#include "battle/BattlePhaseBlock.hpp"
#include "battle/BattleController.hpp"
#include "battle/collision/Collision.hpp"
#include "battle/scenario/ScenarioData.hpp"
#include "battle/BattleCamera.hpp"
#include <string>
#include <cstring>
#include <list>

extern float stage_surface_heights[1280];

namespace th105 {
extern int g_pair_state;
void __cdecl set_session_setup_option(unsigned);
void CBattleManagerStory::continue_battle()
{
    set_session_setup_option(SESSION_REPLAY_NONE);
    fighters[0]->initialize_battle_state();
    fighters[1]->initialize_battle_state();
    g_battle_camera.follow_target();
    g_battle_camera.snap_to_target();
    g_battle_phase_block->restore_round_state();
    g_battle_effect_pool->release_all_effects();
    reset_collision_extents();
    scene_result = 0;
    g_pair_state = 0;
    frame_counter = 0;
    round_start_request = 0;
    g_card_reward_rolls = 0;
    std::memset(stage_surface_heights, 0, sizeof(stage_surface_heights));
    info_manager->bind_fighters();
    fighters[0]->round_marks = 3;
    if (g_battle_phase_block->select_script_label(std::string("Continue")))
        while (g_battle_phase_block->run_scenario_step()) {}
    enter_battle_phase(BattlePhaseRoundIntro);
}

} // namespace th105
