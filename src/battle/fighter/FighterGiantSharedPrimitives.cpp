#include <stddef.h>
#include "characters/Character.hpp"

namespace th105 {

int Character::charge_card_gauge(int value)
{
    if (hand_count >= 4) {
        double scaled = static_cast<double>(value);
        scaled *= 0.5;
        scaled *= card_gain_multiplier;
        int const result = static_cast<int>(scaled);
        card_gauge += result;
        return result;
    }
    if (hand_count >= 3) {
        double scaled = static_cast<double>(value);
        scaled *= 0.6600000262260437;
        scaled *= card_gain_multiplier;
        int const result = static_cast<int>(scaled);
        card_gauge += result;
        return result;
    }
    int const result = static_cast<int>(card_gain_multiplier * value);
    card_gauge += result;
    return result;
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
