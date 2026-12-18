#include "battle/BattleManagerArcade.hpp"
#include "battle/GameMode.hpp"
#include "config/ScoreData.hpp"
#include "input/InputSelection.hpp"
#include "ui/PlayerSlotRecord.hpp"

#include <deque>

namespace th105 {

int __cdecl selector_random_roll(int limit);
unsigned char __cdecl get_stage_for_character(int character_key);
unsigned char __cdecl get_bgm_for_character(int character_key);
extern unsigned char g_round_counter;
unsigned char __cdecl start_async_engine_scene_load(int scene);

void CBattleManagerArcade::finalize_arcade_round_473110()
{
    if (opponent_progress_5b4().opponents_00.empty())
        return;

    const int character = opponent_progress_5b4().opponents_00.front();
    MatchSetup *setup = get_match_setup();
    setup->sides[1].character_key_00 = character;
    if (setup->sides[0].character_key_00 == character)
        setup->sides[1].fighter_option_05 =
            setup->sides[0].fighter_option_05 == 0;
    else
        setup->sides[1].fighter_option_05 = 0;

    if ((get_score_data()->flags_04 & 0x100) != 0) {
        if (setup->sides[0].character_key_00 == 6)
            setup->stage = selector_random_roll(2) ? 14 : 16;
        else
            setup->stage = get_stage_for_character(character);
        setup->bgm_id = get_bgm_for_character(character);
    } else {
        switch (opponent_progress_5b4().round) {
        case 0:
        case 1:
            setup->stage = 0;
            setup->bgm_id = 0;
            break;
        case 2:
        case 3:
            setup->stage = 1;
            setup->bgm_id = 1;
            break;
        case 4:
        case 5:
            setup->stage = 2;
            setup->bgm_id = 2;
            break;
        case 6:
            setup->stage = 3;
            setup->bgm_id = 3;
            break;
        case 7:
            setup->stage = 4;
            setup->bgm_id = 4;
            break;
        case 8:
            setup->stage = 5;
            setup->bgm_id = 5;
            break;
        default:
            break;
        }

        if (setup->sides[0].character_key_00 == 6 ||
            setup->sides[1].character_key_00 == 6)
            setup->stage = 16;
    }

    get_player_slot_record(1)->load_default_deck(
        &setup->sides[1].deck, character);
    start_async_engine_scene_load(4);
}

void CBattleManagerArcade::prepare_battle_setup_472110(MatchSetup *setup)
{
    setup->sides[1].fighter_option_05 = 0;

    std::deque<int> available;
    for (int character = 0; character < 13; ++character) {
        if (character != setup->sides[0].character_key_00) {
            int value = character;
            available.push_back(value);
        }
    }

    std::list<int> &opponents = *reinterpret_cast<std::list<int> *>(
        reinterpret_cast<unsigned char *>(this) + 0x5b4);
    opponents.clear();

    for (int count = 0; count < 7; ++count) {
        unsigned index = selector_random_roll(available.size());
        opponents.push_back(available[index]);
        available.erase(available.begin() + index);
    }

    if (get_score_data()->secondary_available[13])
        opponents.push_back(13);
    if (get_score_data()->secondary_available[14])
        opponents.push_back(14);

    setup->sides[1].character_key_00 = opponents.front();
    opponents.erase(opponents.begin());

    get_player_slot_record(1)->load_default_deck(
        &setup->sides[1].deck, setup->sides[1].character_key_00);

    if ((get_score_data()->flags_04 & 0x100) != 0) {
        if (setup->sides[0].character_key_00 == 6) {
            setup->stage = static_cast<signed char>(
                selector_random_roll(2) ? 14 : 16);
        } else {
            setup->stage = static_cast<signed char>(
                get_stage_for_character(setup->sides[1].character_key_00));
        }
        setup->bgm_id = static_cast<signed char>(
            get_bgm_for_character(setup->sides[1].character_key_00));
    } else {
        setup->stage = 0;
        setup->bgm_id = 0;
        if (setup->sides[0].character_key_00 == 6 ||
            setup->sides[1].character_key_00 == 6) {
            setup->stage = 16;
        }
    }

    *reinterpret_cast<unsigned *>(
        reinterpret_cast<unsigned char *>(this) + 0x5c0) = 1;
    fade_transition_pending_5c4() = 0;
    g_round_counter = 0;
    CBattleManager::prepare_battle_setup_472110(setup);
}

} // namespace th105
