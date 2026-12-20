#include "battle/collision/Collision.hpp"
#include "battle/WeatherIds.hpp"

namespace th105 {

void Character::consume_spirit(short amount, int floor_value)
{
    spirit -= amount;
    if (spirit < 0) {
        spirit = 0;
    }
    if (weather == WEATHER_SPRING_HAZE && floor_value != 1) {
        floor_value = 0;
    }
    if (spirit_regen_delay < floor_value) {
        spirit_regen_delay = static_cast<short>(floor_value);
    }
}

} // namespace th105
