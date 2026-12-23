#include "battle/collision/Collision.hpp"
#include "battle/fighter/FighterCommonUpdate.hpp"

namespace th105 {

void __fastcall run_common_character_update(Character *fighter)
{
    if (fighter->attack_state.hit_stop == 0 &&
        fighter->attack_state.opponent->time_stop == 0) {
        if (is_in_basic_movement_range(fighter)) {
            fighter->update_movement_action_state();
            if (fighter->hit_exchange_hold_frames == 0) {
                fighter->limit = 0;
            }
        }

        if (fighter->current_action >= FighterHitReactionFirst &&
            fighter->current_action < FighterGuardOrRecoveryFirst &&
            fighter->position_y > 0.0f) {
            update_air_recovery(fighter);
        }

        fighter->dispatch_input();
    }
}

} // namespace th105
