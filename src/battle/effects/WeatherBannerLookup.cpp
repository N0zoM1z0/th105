#include "WeatherBanners.hpp"
#include "battle/effects/WeatherBannerLookup.hpp"

namespace th105 {
int __cdecl weather_banner_effect(int weather_id)
{
    return g_weather_banner_effects.find(weather_id)->second;
}
} // namespace th105
