#include "EventSubobject130.hpp"
#include "EventEffectState.hpp"
#include "EventEffectStateData.hpp"
#include "InfoEffectEmitter.hpp"

namespace th105 {

extern int g_announced_weather;
extern int g_weather_forecast;
int __cdecl lookup_event_effect_record(int event_id);

struct BattleObjectManagerPairView {
    unsigned char reserved_00[0x10c];
    float shared_first_10c;
    float shared_second_110;
};

extern BattleObjectManagerPairView *g_battle_object_manager;

void EventSubobject130::announce_weather(int value)
{
    g_announced_weather = value;
    g_info_effect_emitter->emit_effect(
        lookup_event_effect_record(value), 320.0f, 42.0f, 1, 1);
    g_event_effect_state->set_event_id(value);
}

void EventSubobject130::announce_weather_forecast(int event_id)
{
    if (event_id == 16)
        return;

    g_weather_forecast = event_id;
    g_info_effect_emitter->emit_effect(
        lookup_event_effect_record(event_id) + 4,
        320.0f,
        32.0f,
        1,
        1);
}

void *EventSubobject130::set_global_pair(float first, float second)
{
    BattleObjectManagerPairView *const result = g_battle_object_manager;
    result->shared_first_10c = first;
    g_battle_object_manager->shared_second_110 = second;
    return result;
}

} // namespace th105
