#pragma once

namespace th105 {

// The first fourteen IDs are available as fixed weather in Practice.
// Forecasts can also select Random, which resolves to a fixed active ID.
enum WeatherId {
    WEATHER_SUNNY = 0,
    WEATHER_DRIZZLE = 1,
    WEATHER_CLOUDY = 2,
    WEATHER_BLUE_SKY = 3,
    WEATHER_HAIL = 4,
    WEATHER_SPRING_HAZE = 5,
    WEATHER_HEAVY_FOG = 6,
    WEATHER_SNOW = 7,
    WEATHER_SUNSHOWER = 8,
    WEATHER_SPRINKLE = 9,
    WEATHER_WIND_AND_RAIN = 10,
    WEATHER_MOUNTAIN_VAPOR = 11,
    WEATHER_RIVER_MIST = 12,
    WEATHER_TYPHOON = 13,
    WEATHER_RANDOM = 14,
    WEATHER_TENSHI_FINALE = 15,
    WEATHER_NONE = 16,
    // Registered for effects and enables the boost gate on the first hit.
    // Not selected by the normal forecast or Practice controls.
    WEATHER_FIRST_HIT_BOOST = 17
};

enum {
    FIXED_WEATHER_COUNT = WEATHER_RANDOM,
    FORECAST_WEATHER_COUNT = WEATHER_RANDOM + 1
};

} // namespace th105
