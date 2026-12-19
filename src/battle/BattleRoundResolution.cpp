#include "BattleController.hpp"
#include "BattleManagerStory.hpp"
#include "battle/info/InfoManager.hpp"
#include "battle/BattlePhaseBlock.hpp"

#include "battle/collision/Collision.hpp"

namespace th105 {

struct PhaseTallyView {
    void add_clamped_counts(int first, int second, int third);
};

extern unsigned char g_round_counter;

void CBattleManagerStory::on_fighter_defeated(Character *fighter)
{
    const signed char one = 1;

    fighter->terminal_pending = 2;
    if (fighter->fighter_category == 2) {
        if (fighter->hand_count > one) {
            reinterpret_cast<CollisionContext *>(this)
                ->emit_effect_at_collision_center(64, fighter->facing);
            return;
        }

        g_round_counter += one;
        reinterpret_cast<CollisionContext *>(this)
            ->emit_effect_at_collision_center(66, fighter->facing);
        return;
    }

    reinterpret_cast<CollisionContext *>(this)
        ->emit_effect_at_collision_center(67, fighter->facing);
}

void CBattleManagerStory::advance_round_resolution()
{
    unsigned char advanced_terminal_delay = 0;

    if (fighters[0]->terminal_pending != 0) {
        transition_flag = 1;
        if (fighters[0]->terminal_delay <= 0) {
            fighters[0]->terminal_finalize = 1;
            fighters[1]->finalize_sequence_entry_45bb10(0);
            fighters[1]->statistic_candidate = -1;
            enter_battle_phase(4);
            return;
        }
        --fighters[0]->terminal_delay;
        advanced_terminal_delay = 1;
    }

    if (fighters[1]->terminal_pending != 0) {
        if (fighters[1]->post_advance_value > 0) {
            if (fighters[1]->statistic_enable_655 == 0 ||
                transition_flag != 0) {
                fighters[1]->statistic_enable_655 = 0;
                --tally_third;
            }
            if (fighters[1]->statistic_candidate == 0) {
                --tally_second;
            }
        }
        transition_flag = 0;

        if (fighters[1]->consume_spell_sequence_entry() != 0) {
            info_manager->bind_story_values_471d00();
            enter_battle_phase(3);
            return;
        }

        if (fighters[0]->attack_state.round_damage > 5000) {
            outcome_band = -3;
        } else if (fighters[0]->attack_state.round_damage > 2500) {
            outcome_band = -2;
        } else if (fighters[0]->attack_state.round_damage > 0) {
            outcome_band = -1;
        }

        fighters[1]->terminal_finalize = 1;
        if (g_battle_phase_block != 0) {
            reinterpret_cast<PhaseTallyView *>(
                reinterpret_cast<unsigned char *>(g_battle_phase_block) +
                0x3f8)
                ->add_clamped_counts(
                    outcome_band, tally_second, tally_third);
        }
        fighters[0]->terminal_pending = 0;
        fighters[0]->terminal_finalize = 0;
        enter_battle_phase(4);
        return;
    }

    if (advanced_terminal_delay != 0) {
        enter_battle_phase(3);
    }
}

} // namespace th105
