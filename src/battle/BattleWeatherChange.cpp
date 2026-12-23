#include "battle/WeatherIds.hpp"
#include "audio/SystemSounds.hpp"
#include "battle/info/InfoManager.hpp"
#include "battle/effects/BattleEnvironment.hpp"
#include "battle/info/InfoManager.hpp"
#include "battle/BattleState.hpp"
#include "battle/collision/OutcomeRandom.hpp"
#include "battle/effects/WeatherBannerLookup.hpp"

using namespace th105;

void Environment::set_weather(int weather_id, unsigned char announce)
{
    if (announce)
        announce_weather(weather_id);

    if (weather_id != WEATHER_NONE) {
        play_system_sound(SystemSoundWeatherChange);
        g_info_manager->emit_effect(weather_banner_effect(weather_id) + 2, 320.0f, 32.0f, 1, 1);
    }

    g_weather_forecast = weather_id;
    g_weather = weather_id;
    if (weather_id == WEATHER_RANDOM)
        g_weather = selector_random_roll(FIXED_WEATHER_COUNT);
}
