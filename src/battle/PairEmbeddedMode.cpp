#include "PairEmbeddedMode.hpp"
#include "battle/WeatherIds.hpp"
#include "audio/IndexedSoundEvents.hpp"
#include "battle/info/InfoManager.hpp"
#include "battle/effects/BattleEnvironment.hpp"
#include "battle/info/InfoManager.hpp"
#include "battle/BattleState.hpp"
#include "battle/collision/OutcomeRandom.hpp"
#include "battle/effects/EventEffectRecordLookup.hpp"

using namespace th105;

void Environment::set_weather(int mode, unsigned char publish)
{
    if (publish)
        announce_weather(mode);

    if (mode != WEATHER_NONE) {
        dispatch_indexed_event(SystemSoundWeatherChange);
        g_info_manager->emit_effect(
            lookup_event_effect_record(mode) + 2,
            320.0f,
            32.0f,
            1,
            1);
    }

    g_weather_forecast = mode;
    g_weather = mode;
    if (mode == WEATHER_RANDOM)
        g_weather = selector_random_roll(FIXED_WEATHER_COUNT);
}
