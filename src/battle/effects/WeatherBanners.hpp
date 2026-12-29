#pragma once

#include <map>
#include "battle/effects/WeatherBannerLookup.hpp"

namespace th105 {
typedef std::map<int, int> WeatherBannerMap;
extern WeatherBannerMap g_weather_banner_effects;

} // namespace th105
