#include "BattleManagerVirtuals.hpp"
#include "battle/CardRewards.hpp"
#include "BattleController.hpp"
#include "BattleObjectManagerRuntime.hpp"
#include "battle/effects/BattleEnvironment.hpp"
#include "GameMode.hpp"
#include "battle/fighter/FighterPhaseContext.hpp"
#include "input/ReplayStorage.hpp"

namespace th105 {

extern int g_battle_difficulty;
extern "C" const char arcade_bgm_path_format[];
extern "C" void __cdecl load_bgm_source(const char *path);
extern "C" __declspec(dllimport) int __cdecl wsprintfA(
    char *buffer, const char *format, ...);
void __cdecl mt19937_seed_u32(unsigned seed);
int __cdecl selector_random_roll(int limit);

void CBattleManager::prepare_battle_setup(MatchSetup *setup)
{
    char path[260];

    if (get_session_setup_option() == SESSION_REPLAY_PLAYBACK) {
        get_player2_input()->load_setup_slot(0, setup);
    } else if (get_session_setup_option() == SESSION_REPLAY_RECORD) {
        get_player2_input()->reset_slots(
            1, static_cast<int>(get_game_mode()));
        get_player2_input()->save_setup_slot(0, setup);
    }

    g_battle_difficulty = setup->difficulty;
    mt19937_seed_u32(setup->seed_48);
    g_battle_object_manager->reset_render_state();
    set_stage_music(setup->stage, 0);
    wsprintfA(path, arcade_bgm_path_format, setup->bgm_id);
    load_bgm_source(path);

    g_fighter_phase_context->initialize_slot(0, &setup->sides[0], false);
    g_fighter_phase_context->initialize_slot(1, &setup->sides[1], false);
    initialize_fighter_pair();
    transition_state_5b0() = 0;
    g_card_reward_rolls = static_cast<unsigned char>(selector_random_roll(4) + 3);
}

} // namespace th105
