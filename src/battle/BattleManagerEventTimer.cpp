#include "battle/BattleManagerVirtuals.hpp"
#include "battle/WeatherIds.hpp"
#include "battle/effects/BattleEnvironment.hpp"
#include "battle/PairEmbeddedMode.hpp"

namespace th105 {
extern int g_weather;
extern int g_weather_forecast;
extern short g_weather_timer;
extern int g_pair_state;
int __cdecl selector_random_roll(int limit);

void CBattleManager::update_presentation()
{
    if (battle_phase == 2) {
        if (g_weather != WEATHER_NONE) {
            g_weather_timer -= (g_pair_state & 1);
            if (g_weather_timer <= 0) {
                g_weather_timer = 0;
                reinterpret_cast<Environment *>(&frame_counter)
                    ->set_weather(WEATHER_NONE, 1);
            }
        } else {
            ++g_weather_timer;
            if (g_weather_forecast == WEATHER_NONE && g_weather_timer >= 499) {
                reinterpret_cast<BattleEnvironment *>(&frame_counter)
                    ->announce_weather_forecast(selector_random_roll(FORECAST_WEATHER_COUNT));
            } else if (g_weather_timer >= 999) {
                g_weather_timer = 999;
                reinterpret_cast<Environment *>(&frame_counter)
                    ->set_weather(g_weather_forecast, 1);
            }
        }
    }
    CBattleManagerBase::update_presentation();
}
}
