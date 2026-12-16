#include "battle/BattleManagerArcade.hpp"

namespace th105 {
void CBattleManagerArcade::post_pipeline_slot_30()
{
    if (fighter_0c->terminal_pending_4e9 != 0) {
        if (fighter_10->terminal_pending_4e9 != 0) {
            fighter_10->terminal_delay_4e8 = 1;
            fighter_0c->terminal_delay_4e8 = 1;
            transition_5b0 = 2;
            transition_slot_34(3);
            return;
        }
        ++fighter_10->terminal_delay_4e8;
        if (fighter_10->terminal_delay_4e8 == 2) {
            fighter_0c->terminal_finalize_4eb = 1;
            transition_5b0 = 2;
            transition_slot_34(4);
            return;
        }
        ++transition_5b0;
        transition_slot_34(3);
        return;
    }
    if (fighter_10->terminal_pending_4e9 != 0) {
        ++fighter_0c->terminal_delay_4e8;
        if (fighter_0c->terminal_delay_4e8 == 2) {
            fighter_10->terminal_finalize_4eb = 1;
            transition_5b0 = 2;
            transition_slot_34(4);
            return;
        }
        ++transition_5b0;
        transition_slot_34(3);
    }
}
}
