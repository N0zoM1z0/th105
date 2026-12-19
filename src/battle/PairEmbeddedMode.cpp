#include "PairEmbeddedMode.hpp"
#include "battle/info/InfoManager.hpp"
#include "battle/effects/BattleEnvironment.hpp"
#include "battle/info/InfoManager.hpp"

namespace th105 {

extern int g_weather_forecast;
extern int g_weather;
void __cdecl dispatch_indexed_event(unsigned index);
int __cdecl lookup_event_effect_record(int event_id);
int __cdecl selector_random_roll(int limit);

} // namespace th105

using namespace th105;

void Environment::set_weather(int mode, unsigned char publish)
{
    if (publish)
        announce_weather(mode);

    if (mode != 16) {
        dispatch_indexed_event(0x35);
        g_info_manager->emit_effect(
            lookup_event_effect_record(mode) + 2,
            320.0f,
            32.0f,
            1,
            1);
    }

    g_weather_forecast = mode;
    g_weather = mode;
    if (mode == 14)
        g_weather = selector_random_roll(14);
}
