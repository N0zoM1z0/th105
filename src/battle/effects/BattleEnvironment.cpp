#include "BattleEnvironment.hpp"
#include "battle/WeatherIds.hpp"
#include "battle/info/InfoManager.hpp"
#include "battle/BattleObjectManager.hpp"
#include "WeatherSceneryEmitter.hpp"
#include "WeatherScenery.hpp"
#include "battle/info/InfoManager.hpp"
#include "battle/BattleState.hpp"
#include "battle/effects/WeatherBannerLookup.hpp"

using namespace th105;

void Environment::announce_weather(int value)
{
    g_announced_weather = value;
    g_info_manager->emit_effect(weather_banner_effect(value), 320.0f, 42.0f, 1, 1);
    g_weather_scenery->set_sky_weather(value);
}

void Environment::announce_weather_forecast(int event_id)
{
    if (event_id == WEATHER_NONE)
        return;

    g_weather_forecast = event_id;
    g_info_manager->emit_effect(weather_banner_effect(event_id) + 4, 320.0f, 32.0f, 1, 1);
}

BattleObjectManager *Environment::set_background_offset(float x, float y)
{
    BattleObjectManager *const result = g_battle_object_manager;
    result->background_offset_x = x;
    g_battle_object_manager->background_offset_y = y;
    return result;
}
