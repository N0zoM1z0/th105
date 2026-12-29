#include "characters/Character.hpp"

namespace th105 {

// 0x0045AF40 clears the velocity and acceleration pairs at +0xF4..+0x100.
void Character::zero_velocity_acceleration()
{
    velocity_x = 0.0f;
    velocity_y = 0.0f;
    acceleration_x = 0.0f;
    acceleration_y = 0.0f;
}

} // namespace th105
