#include "battle/BattleManagerVirtuals.hpp"
#include "battle/EventSubobject130.hpp"
#include "battle/PairEmbeddedMode.hpp"

namespace th105 {
extern int g_weather;
extern int g_weather_forecast;
extern short g_weather_timer;
extern int g_pair_state;
int __cdecl selector_random_roll(int limit);

void CBattleManager::update_presentation()
{
    if (phase_88 == 2) {
        if (g_weather != 16) {
            g_weather_timer -= (g_pair_state & 1);
            if (g_weather_timer <= 0) {
                g_weather_timer = 0;
                reinterpret_cast<PairEmbeddedModeView *>(&frame_counter_04)
                    ->set_weather(16, 1);
            }
        } else {
            ++g_weather_timer;
            if (g_weather_forecast == 16 && g_weather_timer >= 499) {
                reinterpret_cast<EventSubobject130 *>(&frame_counter_04)
                    ->announce_weather_forecast(selector_random_roll(15));
            } else if (g_weather_timer >= 999) {
                g_weather_timer = 999;
                reinterpret_cast<PairEmbeddedModeView *>(&frame_counter_04)
                    ->set_weather(g_weather_forecast, 1);
            }
        }
    }
    CBattleManagerBase::update_presentation();
}
}
