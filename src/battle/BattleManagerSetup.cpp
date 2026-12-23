#include "BattleManagerVirtuals.hpp"
#include "battle/CardRewards.hpp"
#include "BattleController.hpp"
#include "BattleObjectManager.hpp"
#include "battle/effects/BattleEnvironment.hpp"
#include "GameMode.hpp"
#include "battle/fighter/FighterPhaseContext.hpp"
#include "input/ReplayStorage.hpp"
#include "audio/BgmPlayback.hpp"
#include "battle/BattleStageMusic.hpp"
#include "battle/BattleState.hpp"
#include "battle/collision/OutcomeRandom.hpp"
#include "engine/Mt19937.hpp"
#include <windows.h>

namespace th105 {


void CBattleManager::prepare_battle_setup(MatchSetup *setup)
{
    char path[260];

    if (get_session_setup_option() == SESSION_REPLAY_PLAYBACK) {
        get_replay_storage()->load_setup_slot(0, setup);
    } else if (get_session_setup_option() == SESSION_REPLAY_RECORD) {
        get_replay_storage()->reset_slots(
            1, get_game_mode());
        get_replay_storage()->save_setup_slot(0, setup);
    }

    g_battle_difficulty = setup->difficulty;
    mt19937_seed_u32(setup->seed);
    g_battle_object_manager->reset_render_state();
    change_stage(setup->stage, 0);
    wsprintfA(path, arcade_bgm_path_format, setup->bgm_id);
    load_bgm_source(path);

    g_fighter_phase_context->initialize_slot(0, &setup->sides[0], false);
    g_fighter_phase_context->initialize_slot(1, &setup->sides[1], false);
    initialize_fighter_pair();
    round_intro_index = 0;
    g_card_reward_rolls = selector_random_roll(4) + 3;
}

} // namespace th105
