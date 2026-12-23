#include "WeatherBanners.hpp"
#include "battle/effects/WeatherBannerLookup.hpp"

namespace th105 {
int __cdecl weather_banner_effect(int event_id)
{
    return g_weather_banner_effects.find(event_id)->second;
}
} // namespace th105
