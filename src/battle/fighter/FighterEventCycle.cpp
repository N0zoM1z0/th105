#include "battle/collision/Collision.hpp"
#include "battle/WeatherIds.hpp"
#include "battle/BattleState.hpp"

namespace th105 {

void Character::advance_secondary_event_effect_cycle()
{
    if (g_weather != WEATHER_NONE)
        return;

    switch (g_weather_forecast) {
    case WEATHER_SUNNY:
        announce_weather_forecast(WEATHER_DRIZZLE);
        return;
    case WEATHER_DRIZZLE:
        announce_weather_forecast(WEATHER_CLOUDY);
        return;
    case WEATHER_CLOUDY:
        announce_weather_forecast(WEATHER_BLUE_SKY);
        return;
    case WEATHER_BLUE_SKY:
        announce_weather_forecast(WEATHER_HAIL);
        return;
    case WEATHER_HAIL:
        announce_weather_forecast(WEATHER_SPRING_HAZE);
        return;
    case WEATHER_SPRING_HAZE:
        announce_weather_forecast(WEATHER_HEAVY_FOG);
        return;
    case WEATHER_HEAVY_FOG:
        announce_weather_forecast(WEATHER_SNOW);
        return;
    case WEATHER_SNOW:
        announce_weather_forecast(WEATHER_SUNSHOWER);
        return;
    case WEATHER_SUNSHOWER:
        announce_weather_forecast(WEATHER_SPRINKLE);
        return;
    case WEATHER_SPRINKLE:
        announce_weather_forecast(WEATHER_WIND_AND_RAIN);
        return;
    case WEATHER_WIND_AND_RAIN:
        announce_weather_forecast(WEATHER_MOUNTAIN_VAPOR);
        return;
    case WEATHER_MOUNTAIN_VAPOR:
        announce_weather_forecast(WEATHER_RIVER_MIST);
        return;
    case WEATHER_RIVER_MIST:
        announce_weather_forecast(WEATHER_TYPHOON);
        return;
    case WEATHER_TYPHOON:
        announce_weather_forecast(WEATHER_RANDOM);
        return;
    case WEATHER_RANDOM:
        announce_weather_forecast(WEATHER_SUNNY);
        return;
    default:
        return;
    }
}

} // namespace th105
