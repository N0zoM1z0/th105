#include "battle/BattleManagerVirtuals.hpp"
#include "battle/WeatherIds.hpp"
#include "battle/effects/BattleEnvironment.hpp"
#include "battle/BattleState.hpp"
#include "battle/collision/OutcomeRandom.hpp"

namespace th105 {

void CBattleManager::update_presentation()
{
    if (battle_phase == BattlePhaseFight) {
        if (g_weather != WEATHER_NONE) {
            g_weather_timer -= g_battle_frames & 1;
            if (g_weather_timer <= 0) {
                g_weather_timer = 0;
                set_weather(WEATHER_NONE, true);
            }
        } else {
            ++g_weather_timer;
            if (g_weather_forecast == WEATHER_NONE && g_weather_timer >= 499) {
                announce_weather_forecast(selector_random_roll(FORECAST_WEATHER_COUNT));
            } else if (g_weather_timer >= 999) {
                g_weather_timer = 999;
                set_weather(g_weather_forecast, true);
            }
        }
    }
    CBattleManagerBase::update_presentation();
}
}
