#include "battle/effects/EffectIds.hpp"
#include "BattleController.hpp"
#include "battle/CardRewards.hpp"
#include "BattleManagerStory.hpp"
#include "battle/info/InfoManager.hpp"
#include "battle/BattlePhaseBlock.hpp"

#include "battle/collision/Collision.hpp"

namespace th105 {


void CBattleManagerStory::on_fighter_defeated(Character *fighter)
{
    const signed char one = 1;

    fighter->defeat_state = FighterDefeatStory;
    if (fighter->fighter_category == FighterCategoryStoryOpponent) {
        if (fighter->hand_count > one) {
            emit_effect_at_collision_center(CommonEffectStoryCardDefeatBanner, fighter->facing);
            return;
        }

        g_card_reward_rolls += one;
        emit_effect_at_collision_center(CommonEffectStoryDefeatBanner, fighter->facing);
        return;
    }

    emit_effect_at_collision_center(CommonEffectDefeatBanner, fighter->facing);
}

void CBattleManagerStory::advance_round_resolution()
{
    unsigned char spent_round = 0;

    if (fighters[0]->defeat_state != FighterDefeatNone) {
        player_defeated_in_segment = 1;
        if (fighters[0]->round_marks <= 0) {
            fighters[0]->lost_match = 1;
            fighters[1]->set_story_card_banner(0);
            fighters[1]->story_time_remaining_frames = -1;
            enter_battle_phase(BattlePhaseMatchEnd);
            return;
        }
        --fighters[0]->round_marks;
        spent_round = 1;
    }

    if (fighters[1]->defeat_state != FighterDefeatNone) {
        if (fighters[1]->story_time_limit_frames > 0) {
            if (fighters[1]->story_spell_result_eligible == 0 ||
                player_defeated_in_segment != 0) {
                fighters[1]->story_spell_result_eligible = 0;
                --spell_rank_delta;
            }
            if (fighters[1]->story_time_remaining_frames == 0) {
                --time_rank_delta;
            }
        }
        player_defeated_in_segment = 0;

        if (fighters[1]->consume_spell_sequence_entry() != 0) {
            info_manager->bind_opponent_gauge_values();
            enter_battle_phase(BattlePhaseKnockout);
            return;
        }

        if (fighters[0]->attack_state.round_damage > 5000) {
            damage_rank_delta = -3;
        } else if (fighters[0]->attack_state.round_damage > 2500) {
            damage_rank_delta = -2;
        } else if (fighters[0]->attack_state.round_damage > 0) {
            damage_rank_delta = -1;
        }

        fighters[1]->lost_match = 1;
        if (g_battle_phase_block != 0) {
            g_battle_phase_block->script.story_result.apply_rank_deltas(
                    damage_rank_delta, time_rank_delta, spell_rank_delta);
        }
        fighters[0]->defeat_state = FighterDefeatNone;
        fighters[0]->lost_match = 0;
        enter_battle_phase(BattlePhaseMatchEnd);
        return;
    }

    if (spent_round != 0) {
        enter_battle_phase(BattlePhaseKnockout);
    }
}

} // namespace th105
