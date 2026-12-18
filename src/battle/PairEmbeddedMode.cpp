#include "PairEmbeddedMode.hpp"
#include "battle/effects/BattleEnvironment.hpp"
#include "battle/effects/InfoEffectEmitter.hpp"

namespace th105 {

extern int g_weather_forecast;
extern int g_weather;
void __cdecl dispatch_indexed_event(unsigned index);
int __cdecl lookup_event_effect_record(int event_id);
int __cdecl selector_random_roll(int limit);

void PairEmbeddedModeView::set_weather(
    int mode, unsigned char publish)
{
    if (publish)
        reinterpret_cast<BattleEnvironment *>(this)->announce_weather(mode);

    if (mode != 16) {
        dispatch_indexed_event(0x35);
        g_info_effect_emitter->emit_effect(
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

} // namespace th105
