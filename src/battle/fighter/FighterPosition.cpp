#include "battle/collision/Collision.hpp"

namespace th105 {

void __fastcall integrate_and_clamp_fighter_position(void *raw_fighter)
{
    Character *fighter = static_cast<Character *>(raw_fighter);
    if (fighter->attack_state.hit_stop != 0 ||
        fighter->attack_state.opponent->time_stop != 0) {
        return;
    }

    const float delta_x =
        static_cast<float>(static_cast<signed char>(fighter->facing)) *
        (fighter->body_overlap_x + fighter->velocity_x +
         fighter->attack_state.opponent->corner_pushback) *
        fighter->x_scale_4dc;

    const signed char edge = fighter->classify_fighter_x_boundary();
    if (0.0 <= delta_x * static_cast<float>(edge) &&
        static_cast<char>(
            fighter->test_proposed_x_against_stage_height(delta_x)) == 0) {
        fighter->position_x += delta_x;
    }

    if (fighter->position_x < 40.0f) {
        fighter->position_x = 40.0f;
    }
    if (fighter->position_x > 1240.0f) {
        fighter->position_x = 1240.0f;
    }

    fighter->position_y += fighter->y_scale_4e0 * fighter->velocity_y;
    if (static_cast<char>(is_y_at_or_below_stage_surface(fighter)) != 0) {
        fighter->position_y = stage_surface_height_at_x(fighter);
    }
}

} // namespace th105
