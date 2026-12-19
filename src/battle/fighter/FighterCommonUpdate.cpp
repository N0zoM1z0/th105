#include "battle/collision/Collision.hpp"

namespace th105 {

bool __fastcall is_state_13c_below_32(void *fighter);
void __fastcall update_common_fighter_state_window(void *fighter);

void __fastcall run_common_character_update(void *raw_fighter)
{
    Character *fighter = static_cast<Character *>(raw_fighter);
    if (fighter->attack_state.hit_stop == 0 &&
        fighter->attack_state.opponent->time_stop == 0) {
        if (is_state_13c_below_32(fighter)) {
            fighter->update_movement_action_state();
            if (fighter->field_4a4 == 0) {
                fighter->limit = 0;
            }
        }

        if (fighter->current_action >= 0x32 &&
            fighter->current_action < 0x96 &&
            fighter->position_y > 0.0f) {
            update_common_fighter_state_window(fighter);
        }

        fighter->dispatch_input();
    }
}

} // namespace th105
