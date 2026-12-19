#include "battle/BattleManagerStory.hpp"
#include "battle/SharedBattleRuntime.hpp"
#include "battle/info/InfoManager.hpp"
#include "characters/Character.hpp"
#include "battle/BattlePhaseBlock.hpp"
#include "battle/BattleController.hpp"
#include "battle/collision/Collision.hpp"
#include "battle/scenario/ScenarioData.hpp"
#include "battle/scenario/ScenarioTransition.hpp"
#include "battle/BattleCamera.hpp"
#include <string>
#include <cstring>
#include <list>

extern float stage_surface_heights[1280];

namespace th105 {
struct BattlePhaseBlockRoundView {
    unsigned char prefix[0x68];
    CScenarioData scenario;
    void *selected_input_58c;
    int selected_column_590;
    signed char page_index;
    signed char story_character;
    unsigned char reserved_596[2];
    std::list<int> source;
    std::list<int> destination;
    void restore_round_state()
    {
        destination = source;
        scenario.reset_runtime_state();
    }
};
typedef char RoundPhaseScenario_offset[offsetof(BattlePhaseBlockRoundView,scenario)==0x68?1:-1];
typedef char RoundPhaseLists_source[offsetof(BattlePhaseBlockRoundView,source)==0x598?1:-1];
typedef char RoundPhaseLists_dest[offsetof(BattlePhaseBlockRoundView,destination)==0x5a4?1:-1];
extern int g_pair_state;
extern unsigned char g_round_counter;
void __cdecl set_session_setup_option(unsigned);
void CBattleManagerStory::continue_battle()
{
    set_session_setup_option(0);
    fighters[0]->initialize_battle_state();
    fighters[1]->initialize_battle_state();
    g_battle_camera.follow_target();
    g_battle_camera.snap_to_target();
    reinterpret_cast<BattlePhaseBlockRoundView *>(g_battle_phase_block)->restore_round_state();
    g_battle_effect_pool->release_all_effects();
    reset_collision_extents();
    scene_result = 0;
    g_pair_state = 0;
    frame_counter = 0;
    pending = 0;
    g_round_counter = 0;
    std::memset(stage_surface_heights, 0, sizeof(stage_surface_heights));
    info_manager->bind_fighters();
    fighters[0]->round_marks = 3;
    if (reinterpret_cast<ScenarioTransitionView *>(g_battle_phase_block)
            ->dispatch_owned_string(std::string("Continue")))
        while (g_battle_phase_block->run_scenario_step()) {}
    enter_battle_phase(1);
}

} // namespace th105
