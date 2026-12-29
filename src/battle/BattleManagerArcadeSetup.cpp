#include "characters/CharacterIds.hpp"
#include "ui/scene/SceneTransitionState.hpp"
#include "battle/BattleManagerArcade.hpp"
#include "battle/CardRewards.hpp"
#include "battle/GameMode.hpp"
#include "config/ScoreData.hpp"
#include "input/InputSelection.hpp"
#include "ui/profile/PlayerSlotRecord.hpp"

#include <deque>
#include "battle/collision/OutcomeRandom.hpp"
#include "battle/fighter/CharacterStageBgmLookup.hpp"
#include "ui/scene/AsyncSceneLoad.hpp"
#include "battle/StageIds.hpp"

namespace th105 {

void CBattleManagerArcade::preload_next_opponent()
{
    if (arcade_progress.pending_opponents.empty())
        return;

    const int character = arcade_progress.pending_opponents.front();
    MatchSetup *setup = get_match_setup();
    setup->sides[1].character_key = character;
    if (setup->sides[0].character_key == character)
        setup->sides[1].palette = setup->sides[0].palette == 0;
    else
        setup->sides[1].palette = 0;

    if ((get_score_data()->story_progress_flags & ScoreData::FINAL_STORY_ROUTE_CLEARED) != 0) {
        if (setup->sides[0].character_key == CharacterRemilia)
            setup->stage = selector_random_roll(2) ? StageScarletLibrary : StageScarletLobby;
        else
            setup->stage = get_stage_for_character(character);
        setup->bgm_id = get_bgm_for_character(character);
    } else {
        switch (arcade_progress.match_number) {
        case 0:
        case 1:
            setup->stage = StageCollapsedShrine;
            setup->bgm_id = BgmCollapsedShrine;
            break;
        case 2:
        case 3:
            setup->stage = StageForestOfMagic;
            setup->bgm_id = BgmForestOfMagic;
            break;
        case 4:
        case 5:
            setup->stage = StageGenbuRavine;
            setup->bgm_id = BgmGenbuRavine;
            break;
        case 6:
            setup->stage = StageYoukaiMountain;
            setup->bgm_id = BgmYoukaiMountain;
            break;
        case 7:
            setup->stage = StageSeaOfClouds;
            setup->bgm_id = BgmIku;
            break;
        case 8:
            setup->stage = StageBhavaAgra;
            setup->bgm_id = BgmTenshi;
            break;
        default:
            break;
        }

        if (setup->sides[0].character_key == CharacterRemilia ||
            setup->sides[1].character_key == CharacterRemilia)
            setup->stage = StageScarletLobby;
    }

    get_player_slot_record(1)->load_default_deck(&setup->sides[1].deck, character);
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

    get_player_slot_record(1)->load_default_deck(&setup->sides[1].deck,
                                                 setup->sides[1].character_key);

    if ((get_score_data()->story_progress_flags & ScoreData::FINAL_STORY_ROUTE_CLEARED) != 0) {
        if (setup->sides[0].character_key == CharacterRemilia) {
            setup->stage = selector_random_roll(2) ? StageScarletLibrary : StageScarletLobby;
        } else {
            setup->stage = get_stage_for_character(setup->sides[1].character_key);
        }
        setup->bgm_id = get_bgm_for_character(setup->sides[1].character_key);
    } else {
        setup->stage = StageCollapsedShrine;
        setup->bgm_id = BgmCollapsedShrine;
        if (setup->sides[0].character_key == CharacterRemilia ||
            setup->sides[1].character_key == CharacterRemilia) {
            setup->stage = StageScarletLobby;
        }
    }

    arcade_progress.match_number = 1;
    arcade_progress.opponent_swap_pending = 0;
    g_card_reward_rolls = 0;
    CBattleManager::prepare_battle_setup(setup);
}

} // namespace th105
