#include <stddef.h>
#include "characters/Character.hpp"

namespace th105 {

int Character::charge_card_gauge(int base_charge)
{
    // Unlike collision awards, action gain uses fixed counts and does not cap the meter.
    if (hand_count >= 4) {
        double scaled = static_cast<double>(base_charge);
        scaled *= 0.5;
        scaled *= card_gain_multiplier;
        int const gained = static_cast<int>(scaled);
        card_gauge += gained;
        return gained;
    }
    if (hand_count >= 3) {
        double scaled = static_cast<double>(base_charge);
        scaled *= static_cast<double>(0.66f);
        scaled *= card_gain_multiplier;
        int const gained = static_cast<int>(scaled);
        card_gauge += gained;
        return gained;
    }
    int const gained = static_cast<int>(card_gain_multiplier * base_charge);
    card_gauge += gained;
    return gained;
}

void Character::face_opponent_and_flip_horizontal_velocity()
{
    signed char const negative = -1;
    if (facing == 1 && position_x > attack_state.opponent->position_x) {
        float const old_velocity = velocity_x;
        facing = negative;
        velocity_x = -old_velocity;
    }
    if (facing == negative && position_x < attack_state.opponent->position_x) {
        float const old_velocity = velocity_x;
        facing = 1;
        velocity_x = -old_velocity;
    }
}

} // namespace th105
