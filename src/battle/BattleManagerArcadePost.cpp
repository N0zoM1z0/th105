#include "battle/BattleManagerArcade.hpp"

namespace th105 {
void CBattleManagerArcade::advance_round_resolution()
{
    if (fighters[0]->defeat_state != FighterDefeatNone) {
        if (fighters[1]->defeat_state != FighterDefeatNone) {
            fighters[1]->round_marks = 1;
            fighters[0]->round_marks = 1;
            round_intro_index = 2;
            enter_battle_phase(BattlePhaseKnockout);
            return;
        }
        ++fighters[1]->round_marks;
        if (fighters[1]->round_marks == 2) {
            fighters[0]->lost_match = 1;
            round_intro_index = 2;
            enter_battle_phase(BattlePhaseMatchEnd);
            return;
        }
        ++round_intro_index;
        enter_battle_phase(BattlePhaseKnockout);
        return;
    }
    if (fighters[1]->defeat_state != FighterDefeatNone) {
        ++fighters[0]->round_marks;
        if (fighters[0]->round_marks == 2) {
            fighters[1]->lost_match = 1;
            round_intro_index = 2;
            enter_battle_phase(BattlePhaseMatchEnd);
            return;
        }
        ++round_intro_index;
        enter_battle_phase(BattlePhaseKnockout);
    }
}
}
