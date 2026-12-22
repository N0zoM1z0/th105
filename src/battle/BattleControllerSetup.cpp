#include "characters/CharacterIds.hpp"
#include "BattleController.hpp"
#include "battle/CardRewards.hpp"
#include "battle/SharedBattleRuntime.hpp"
#include "BattleManagerStory.hpp"
#include "battle/info/InfoManager.hpp"
#include "battle/BattlePhaseBlock.hpp"
#include "input/InputSelection.hpp"

#include "battle/effects/BattleEnvironment.hpp"
#include "BattleObjectManagerRuntime.hpp"
#include "battle/fighter/FighterPhaseContext.hpp"
#include "battle/collision/Collision.hpp"
#include "BattleCamera.hpp"
#include "GameMode.hpp"
#include "input/ReplayStorage.hpp"

namespace th105 {

void __cdecl mt19937_seed_u32(unsigned seed);
void __cdecl set_session_setup_option(unsigned option);
CInputManager *__cdecl get_selected_input(unsigned side);
unsigned char __cdecl get_stage_for_character(int character_key);
unsigned char __cdecl get_bgm_for_character(int character_key);
extern int g_battle_difficulty;
extern "C" const char arcade_bgm_path_format[];
extern "C" void __cdecl play_bgm(const char *path);
extern "C" __declspec(dllimport) int __cdecl wsprintfA(
    char *buffer,
    const char *format,
    ...);


inline signed char current_phase_setup_slot()
{
    return g_battle_phase_block->page_index;
}

void CBattleManagerStory::prepare_match_roster()
{
    if (get_session_setup_option() == SESSION_REPLAY_PLAYBACK) {
        get_player2_input()->load_setup_slot(
            current_phase_setup_slot(), get_match_setup());
    } else if (get_session_setup_option() == SESSION_REPLAY_RECORD) {
        get_player2_input()->save_setup_slot(
            current_phase_setup_slot(), get_match_setup());
    }

    // Drop the effects the outgoing fighter spawned.
    g_battle_effect_pool->forget_effect_emitter(fighters[1]);
    g_fighter_phase_context->retire_slot(1);
    g_fighter_phase_context->swap_slots(1, 2);
    fighters[1] = g_fighter_phase_context->get_slot_character(1);

    if (!g_fighter_phase_context->is_slot_active(1)) {
        fighters[1]->set_opponent(fighters[0]);
        fighters[1]->initialize_battle_state();
        g_fighter_phase_context->finish_fighter_slot_setup(1);
    }

    fighters[0]->set_opponent(fighters[1]);
    g_battle_camera.track_positions(
        &fighters[0]->position_x,
        &fighters[0]->position_y,
        &fighters[1]->position_x,
        &fighters[1]->position_y);
    frame_counter = 0;
    round_start_request = 0;
    fighters[0]->attack_state.health = fighters[0]->attack_state.max_health;
    info_manager->bind_story_opponent();
    g_battle_phase_block->load_next_story_page();
    enter_battle_phase(BattlePhaseEntrance);
}

void CBattleManagerStory::prepare_battle_setup(MatchSetup *setup)
{
    char path[260];

    if (static_cast<int>(get_game_mode()) == GAME_MODE_STORY &&
        get_session_setup_option() == SESSION_REPLAY_NONE) {
        set_session_setup_option(SESSION_REPLAY_RECORD);
    }

    if (get_session_setup_option() == SESSION_REPLAY_PLAYBACK) {
        get_player2_input()->load_setup_slot(0, setup);
    }

    info_manager = static_cast<CInfoManagerStory *>(g_info_manager);
    if (g_battle_phase_block != 0) {
        g_battle_phase_block->initialize_story(
            setup->sides[0].character_key,
            get_selected_input(0),
            setup->difficulty);
        g_battle_phase_block->read_opponent_row(
            &setup->sides[1]);
    }

    if (get_session_setup_option() == SESSION_REPLAY_RECORD) {
        signed char slot_count = g_battle_phase_block->page_count;
        get_player2_input()->reset_slots(
            slot_count, static_cast<int>(get_game_mode()));
        get_player2_input()->save_setup_slot(0, setup);
    }

    mt19937_seed_u32(setup->seed);
    int match_identifier = setup->difficulty;
    BattleObjectManager *object_manager = g_battle_object_manager;
    g_battle_difficulty = match_identifier;
    object_manager->reset_render_state();
    g_fighter_phase_context->initialize_slot(0, &setup->sides[0], false);
    g_fighter_phase_context->initialize_slot(1, &setup->sides[1], false);
    initialize_fighter_pair();

    if (g_battle_phase_block != 0) {
        g_battle_phase_block->load_next_story_page();
    } else {
        if (setup->sides[0].character_key == CharacterRemilia) {
            setup->stage = 16;
        } else {
            setup->stage = get_stage_for_character(
                setup->sides[1].character_key);
        }
        setup->bgm_id = get_bgm_for_character(
            setup->sides[1].character_key);
        change_stage(setup->stage, 0);
        wsprintfA(
            path,
            arcade_bgm_path_format,
            setup->bgm_id);
        play_bgm(path);
        enter_battle_phase(BattlePhaseRoundIntro);
    }

    g_card_reward_rolls = 0;
    remaining_continues = 3;
    continued = 0;
    fighters[0]->round_marks = 3;
    g_battle_camera.follow_target();
}

} // namespace th105
