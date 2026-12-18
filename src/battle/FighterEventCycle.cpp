#include "Collision.hpp"

namespace th105 {

extern int g_weather;
extern int g_weather_forecast;

void Fighter::advance_secondary_event_effect_cycle()
{
    if (g_weather != 16)
        return;

    switch (g_weather_forecast) {
    case 0: event_subobject_130.announce_weather_forecast(1); return;
    case 1: event_subobject_130.announce_weather_forecast(2); return;
    case 2: event_subobject_130.announce_weather_forecast(3); return;
    case 3: event_subobject_130.announce_weather_forecast(4); return;
    case 4: event_subobject_130.announce_weather_forecast(5); return;
    case 5: event_subobject_130.announce_weather_forecast(6); return;
    case 6: event_subobject_130.announce_weather_forecast(7); return;
    case 7: event_subobject_130.announce_weather_forecast(8); return;
    case 8: event_subobject_130.announce_weather_forecast(9); return;
    case 9: event_subobject_130.announce_weather_forecast(10); return;
    case 10: event_subobject_130.announce_weather_forecast(11); return;
    case 11: event_subobject_130.announce_weather_forecast(12); return;
    case 12: event_subobject_130.announce_weather_forecast(13); return;
    case 13: event_subobject_130.announce_weather_forecast(14); return;
    case 14: event_subobject_130.announce_weather_forecast(0); return;
    default: return;
    }
}

} // namespace th105
