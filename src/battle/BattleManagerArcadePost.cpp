#include "battle/BattleManagerArcade.hpp"

namespace th105 {
void CBattleManagerArcade::advance_round_resolution()
{
    if (fighters[0]->terminal_pending != 0) {
        if (fighters[1]->terminal_pending != 0) {
            fighters[1]->terminal_delay = 1;
            fighters[0]->terminal_delay = 1;
            transition = 2;
            enter_battle_phase(3);
            return;
        }
        ++fighters[1]->terminal_delay;
        if (fighters[1]->terminal_delay == 2) {
            fighters[0]->terminal_finalize = 1;
            transition = 2;
            enter_battle_phase(4);
            return;
        }
        ++transition;
        enter_battle_phase(3);
        return;
    }
    if (fighters[1]->terminal_pending != 0) {
        ++fighters[0]->terminal_delay;
        if (fighters[0]->terminal_delay == 2) {
            fighters[1]->terminal_finalize = 1;
            transition = 2;
            enter_battle_phase(4);
            return;
        }
        ++transition;
        enter_battle_phase(3);
    }
}
}
