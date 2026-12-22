#include "characters/CharacterIds.hpp"
#include "ui/scene/SceneTransitionState.hpp"
#include "battle/BattleManagerArcade.hpp"
#include "battle/CardRewards.hpp"
#include "battle/GameMode.hpp"
#include "config/ScoreData.hpp"
#include "input/InputSelection.hpp"
#include "ui/profile/PlayerSlotRecord.hpp"

#include <deque>

namespace th105 {

int __cdecl selector_random_roll(int limit);
unsigned char __cdecl get_stage_for_character(int character_key);
unsigned char __cdecl get_bgm_for_character(int character_key);
unsigned char __cdecl start_async_engine_scene_load(int scene);

void CBattleManagerArcade::preload_next_opponent()
{
    if (arcade_progress.pending_opponents.empty())
        return;

    const int character = arcade_progress.pending_opponents.front();
    MatchSetup *setup = get_match_setup();
    setup->sides[1].character_key = character;
    if (setup->sides[0].character_key == character)
        setup->sides[1].palette =
            setup->sides[0].palette == 0;
    else
        setup->sides[1].palette = 0;

    if ((get_score_data()->story_progress_flags & ScoreData::FINAL_STORY_ROUTE_CLEARED) != 0) {
        if (setup->sides[0].character_key == CharacterRemilia)
            setup->stage = selector_random_roll(2) ? 14 : 16;
        else
            setup->stage = get_stage_for_character(character);
        setup->bgm_id = get_bgm_for_character(character);
    } else {
        switch (arcade_progress.match_number) {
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

        if (setup->sides[0].character_key == CharacterRemilia ||
            setup->sides[1].character_key == CharacterRemilia)
            setup->stage = 16;
    }

    get_player_slot_record(1)->load_default_deck(
        &setup->sides[1].deck, character);
    start_async_engine_scene_load(SceneLoadStoryOpponent);
}

void CBattleManagerArcade::prepare_battle_setup(MatchSetup *setup)
{
    setup->sides[1].palette = 0;

    std::deque<int> available;
    for (int character = 0; character < CharacterIku; ++character) {
        if (character != setup->sides[0].character_key) {
            int value = character;
            available.push_back(value);
        }
    }

    std::list<int> &opponents = arcade_progress.pending_opponents;
    opponents.clear();

    for (int count = 0; count < 7; ++count) {
        unsigned index = selector_random_roll(available.size());
        opponents.push_back(available[index]);
        available.erase(available.begin() + index);
    }

    if (get_score_data()->arcade_reward_available[CharacterIku])
        opponents.push_back(CharacterIku);
    if (get_score_data()->arcade_reward_available[CharacterTenshi])
        opponents.push_back(CharacterTenshi);

    setup->sides[1].character_key = opponents.front();
    opponents.erase(opponents.begin());

    get_player_slot_record(1)->load_default_deck(
        &setup->sides[1].deck, setup->sides[1].character_key);

    if ((get_score_data()->story_progress_flags & ScoreData::FINAL_STORY_ROUTE_CLEARED) != 0) {
        if (setup->sides[0].character_key == CharacterRemilia) {
            setup->stage = static_cast<signed char>(
                selector_random_roll(2) ? 14 : 16);
        } else {
            setup->stage = static_cast<signed char>(
                get_stage_for_character(setup->sides[1].character_key));
        }
        setup->bgm_id = static_cast<signed char>(
            get_bgm_for_character(setup->sides[1].character_key));
    } else {
        setup->stage = 0;
        setup->bgm_id = 0;
        if (setup->sides[0].character_key == CharacterRemilia ||
            setup->sides[1].character_key == CharacterRemilia) {
            setup->stage = 16;
        }
    }

    arcade_progress.match_number = 1;
    arcade_progress.opponent_swap_pending = 0;
    g_card_reward_rolls = 0;
    CBattleManager::prepare_battle_setup(setup);
}

} // namespace th105
