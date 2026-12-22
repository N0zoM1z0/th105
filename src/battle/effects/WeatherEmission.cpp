#include "battle/effects/EventEffectStateData.hpp"
#include "battle/WeatherIds.hpp"
#include "audio/IndexedSoundEvents.hpp"
class WeatherEffectObject;
namespace th105 {
extern unsigned char g_battle_stage;
extern int g_event_runtime_state;
extern int g_event_runtime_zero;
int __cdecl selector_random_roll(int);
WeatherEffectObject *__cdecl emit_weather_effect(int, float, float, int, int);
#define T static_cast<unsigned>(g_event_runtime_zero)
#define R(n) static_cast<float>(static_cast<unsigned>(selector_random_roll(n)))
void __cdecl update_weather_emission(int weather_id)
{
    ++g_event_runtime_zero;
    if (g_event_runtime_state != weather_id) {
        g_event_runtime_state = weather_id;
        g_event_runtime_zero = 0;
    }
    short category = 0;
    switch (static_cast<signed char>(g_battle_stage)) {
    case 4: case 6: case 14: case 16: category = 1; break;
    case 5: category = 2; break;
    case 0: category = 0; break;
    case 1: category = 0; break;
    case 2: category = 0; break;
    case 3: category = 0; break;
    case 10: category = 0; break;
    case 11: category = 0; break;
    case 12: category = 0; break;
    case 13: category = 0; break;
    case 15: category = 0; break;
    case 17: category = 0; break;
    case 18: category = 0; break;
    }
    switch (weather_id) {
    case WEATHER_NONE:
        g_event_effect_state->target_background_red = 0.0f;
        g_event_effect_state->target_background_green = 0.0f;
        g_event_effect_state->target_background_blue = 0.0f;
        break;
    case WEATHER_SUNNY:
        if (category == 2) {
            g_event_effect_state->target_background_red = -0.5f;
            g_event_effect_state->target_background_green = -0.5f;
            g_event_effect_state->target_background_blue = -0.0f;
            if (T == 0) emit_weather_effect(151,0.0f,900.0f,1,-2);
            if (T % 180u == 0) emit_weather_effect(152,static_cast<float>(R(640)+320.0),1980.0f,1,1);
            if (T % 180u == 45) emit_weather_effect(153,static_cast<float>(R(640)+320.0),1980.0f,-1,1);
            if (T % 180u == 90) emit_weather_effect(154,static_cast<float>(R(640)+320.0),1980.0f,1,1);
            if (T % 180u == 135) emit_weather_effect(155,static_cast<float>(R(640)+320.0),1980.0f,-1,1);
        } else {
            g_event_effect_state->target_background_red = 0.0f;
            g_event_effect_state->target_background_green = 0.0f;
            g_event_effect_state->target_background_blue = 0.0f;
            if (T == 0) emit_weather_effect(5,1280.0f,900.0f,1,1);
            if (category == 0) {
                if (T % 180u == 0) emit_weather_effect(1,R(1280),900.0f,1,1);
                if (T % 180u == 45) emit_weather_effect(2,R(1280),900.0f,1,1);
                if (T % 180u == 90) emit_weather_effect(3,R(1280),900.0f,1,1);
                if (T % 180u == 135) emit_weather_effect(4,R(1280),900.0f,1,1);
            }
        }
        break;
    case WEATHER_DRIZZLE:
        if (category == 2) {
            g_event_effect_state->target_background_red = -0.5f;
            g_event_effect_state->target_background_green = -0.5f;
            g_event_effect_state->target_background_blue = -0.0f;
            if (T == 0) emit_weather_effect(151,0.0f,900.0f,1,-2);
            if (T % 180u == 0) emit_weather_effect(152,static_cast<float>(R(640)+320.0),1980.0f,1,1);
            if (T % 180u == 45) emit_weather_effect(153,static_cast<float>(R(640)+320.0),1980.0f,-1,1);
            if (T % 180u == 90) emit_weather_effect(154,static_cast<float>(R(640)+320.0),1980.0f,1,1);
            if (T % 180u == 135) emit_weather_effect(155,static_cast<float>(R(640)+320.0),1980.0f,-1,1);
        } else if (category == 0) {
            if (T == 0) dispatch_indexed_event(SystemSoundRainWeather);
            g_event_effect_state->target_background_red = 0.0f;
            g_event_effect_state->target_background_green = 0.0f;
            g_event_effect_state->target_background_blue = 0.0f;
            if (T % 90u == 0) emit_weather_effect(11,-R(480),1560.0f,1,1);
        }
        break;
    case WEATHER_CLOUDY:
        if (category == 2) {
            g_event_effect_state->target_background_red = -0.5f;
            g_event_effect_state->target_background_green = -0.5f;
            g_event_effect_state->target_background_blue = -0.0f;
            if (T == 0) emit_weather_effect(151,0.0f,900.0f,1,-2);
            if (T % 180u == 0) emit_weather_effect(152,static_cast<float>(R(640)+320.0),1980.0f,1,1);
            if (T % 180u == 45) emit_weather_effect(153,static_cast<float>(R(640)+320.0),1980.0f,-1,1);
            if (T % 180u == 90) emit_weather_effect(154,static_cast<float>(R(640)+320.0),1980.0f,1,1);
            if (T % 180u == 135) emit_weather_effect(155,static_cast<float>(R(640)+320.0),1980.0f,-1,1);
        } else if (category == 0) {
            g_event_effect_state->target_background_red = -0.03f;
            g_event_effect_state->target_background_green = -0.03f;
            g_event_effect_state->target_background_blue = -0.03f;
        } else {
            g_event_effect_state->target_background_red = 0.0f;
            g_event_effect_state->target_background_green = 0.0f;
            g_event_effect_state->target_background_blue = 0.0f;
        }
        break;
    case WEATHER_BLUE_SKY:
        if (category == 2) {
            g_event_effect_state->target_background_red = -0.5f;
            g_event_effect_state->target_background_green = -0.5f;
            g_event_effect_state->target_background_blue = -0.0f;
            if (T == 0) emit_weather_effect(151,0.0f,900.0f,1,-2);
            if (T % 180u == 0) emit_weather_effect(152,static_cast<float>(R(640)+320.0),1980.0f,1,1);
            if (T % 180u == 45) emit_weather_effect(153,static_cast<float>(R(640)+320.0),1980.0f,-1,1);
            if (T % 180u == 90) emit_weather_effect(154,static_cast<float>(R(640)+320.0),1980.0f,1,1);
            if (T % 180u == 135) emit_weather_effect(155,static_cast<float>(R(640)+320.0),1980.0f,-1,1);
        } else {
            g_event_effect_state->target_background_red = 0.0f;
            g_event_effect_state->target_background_green = 0.0f;
            g_event_effect_state->target_background_blue = 0.0f;
        }
        break;
    case WEATHER_HAIL:
        if (category == 2) {
            g_event_effect_state->target_background_red = -0.5f;
            g_event_effect_state->target_background_green = -0.5f;
            g_event_effect_state->target_background_blue = -0.0f;
            if (T == 0) emit_weather_effect(151,0.0f,900.0f,1,-2);
            if (T % 180u == 0) emit_weather_effect(152,static_cast<float>(R(640)+320.0),1980.0f,1,1);
            if (T % 180u == 45) emit_weather_effect(153,static_cast<float>(R(640)+320.0),1980.0f,-1,1);
            if (T % 180u == 90) emit_weather_effect(154,static_cast<float>(R(640)+320.0),1980.0f,1,1);
            if (T % 180u == 135) emit_weather_effect(155,static_cast<float>(R(640)+320.0),1980.0f,-1,1);
        } else if (category == 0) {
            g_event_effect_state->target_background_red = -0.1f;
            g_event_effect_state->target_background_green = -0.1f;
            g_event_effect_state->target_background_blue = -0.1f;
            if (T == 0) dispatch_indexed_event(SystemSoundHailWeather);
            if (T % 4u == 0) {
                emit_weather_effect(41,static_cast<float>(R(1280)-480.0),static_cast<float>(1560.0 - R(280)),1,1);
            }
            if (T % 4u == 2) {
                emit_weather_effect(42,static_cast<float>(R(1280)-480.0),static_cast<float>(1560.0 - R(280)),1,-1);
            }
        } else {
            g_event_effect_state->target_background_red = 0.0f;
            g_event_effect_state->target_background_green = 0.0f;
            g_event_effect_state->target_background_blue = 0.0f;
        }
        break;
    case WEATHER_SPRING_HAZE:
        if (category == 2) {
            g_event_effect_state->target_background_red = -0.5f;
            g_event_effect_state->target_background_green = -0.5f;
            g_event_effect_state->target_background_blue = -0.0f;
            if (T == 0) emit_weather_effect(151,0.0f,900.0f,1,-2);
            if (T % 180u == 0) emit_weather_effect(152,static_cast<float>(R(640)+320.0),1980.0f,1,1);
            if (T % 180u == 45) emit_weather_effect(153,static_cast<float>(R(640)+320.0),1980.0f,-1,1);
            if (T % 180u == 90) emit_weather_effect(154,static_cast<float>(R(640)+320.0),1980.0f,1,1);
            if (T % 180u == 135) emit_weather_effect(155,static_cast<float>(R(640)+320.0),1980.0f,-1,1);
        } else {
            g_event_effect_state->target_background_red = 0.0f;
            g_event_effect_state->target_background_green = 0.0f;
            g_event_effect_state->target_background_blue = 0.0f;
        }
        break;
    case WEATHER_HEAVY_FOG:
        if (category == 2) {
            g_event_effect_state->target_background_red = -0.5f;
            g_event_effect_state->target_background_green = -0.5f;
            g_event_effect_state->target_background_blue = -0.0f;
            if (T == 0) emit_weather_effect(151,0.0f,900.0f,1,-2);
            if (T % 180u == 0) emit_weather_effect(152,static_cast<float>(R(640)+320.0),1980.0f,1,1);
            if (T % 180u == 45) emit_weather_effect(153,static_cast<float>(R(640)+320.0),1980.0f,-1,1);
            if (T % 180u == 90) emit_weather_effect(154,static_cast<float>(R(640)+320.0),1980.0f,1,1);
            if (T % 180u == 135) emit_weather_effect(155,static_cast<float>(R(640)+320.0),1980.0f,-1,1);
        } else if (category == 0 || g_battle_stage == 16) {
            g_event_effect_state->target_background_red = 0.05f;
            g_event_effect_state->target_background_green = 0.05f;
            g_event_effect_state->target_background_blue = 0.05f;
            if (T == 0) emit_weather_effect(61,640.0f,-100.0f,1,1);
            if (T % 30u == 0) {
                emit_weather_effect(62,R(1280),R(480),1,1);
            }
            if (T % 30u == 15) {
                emit_weather_effect(63,R(1280),R(480),1,1);
            }
        } else {
            g_event_effect_state->target_background_red = 0.0f;
            g_event_effect_state->target_background_green = 0.0f;
            g_event_effect_state->target_background_blue = 0.0f;
        }
        break;
    case WEATHER_SNOW:
        if (category == 2) {
            g_event_effect_state->target_background_red = -0.5f;
            g_event_effect_state->target_background_green = -0.5f;
            g_event_effect_state->target_background_blue = -0.0f;
            if (T == 0) emit_weather_effect(151,0.0f,900.0f,1,-2);
            if (T % 180u == 0) emit_weather_effect(152,static_cast<float>(R(640)+320.0),1980.0f,1,1);
            if (T % 180u == 45) emit_weather_effect(153,static_cast<float>(R(640)+320.0),1980.0f,-1,1);
            if (T % 180u == 90) emit_weather_effect(154,static_cast<float>(R(640)+320.0),1980.0f,1,1);
            if (T % 180u == 135) emit_weather_effect(155,static_cast<float>(R(640)+320.0),1980.0f,-1,1);
        } else if (category == 0) {
            g_event_effect_state->target_background_red = -0.1f;
            g_event_effect_state->target_background_green = -0.1f;
            g_event_effect_state->target_background_blue = -0.1f;
            if (T == 0) emit_weather_effect(151,0.0f,900.0f,1,-2);
            if (T % 6u == 0) {
                if (static_cast<unsigned>(selector_random_roll(100)) <= 50)
                    emit_weather_effect(71,R(1280),static_cast<float>(R(640) + 480.0),1,1);
                else
                    emit_weather_effect(71,R(1280),static_cast<float>(R(640) + 480.0),-1,1);
            }
            if (T % 90u == 0) {
                emit_weather_effect(72,R(1280),static_cast<float>(R(640) + 480.0),1,1);
            }
        } else {
            g_event_effect_state->target_background_red = 0.0f;
            g_event_effect_state->target_background_green = 0.0f;
            g_event_effect_state->target_background_blue = 0.0f;
        }
        break;
    case WEATHER_SUNSHOWER:
        if (category == 2) {
            g_event_effect_state->target_background_red = -0.5f;
            g_event_effect_state->target_background_green = -0.5f;
            g_event_effect_state->target_background_blue = -0.0f;
            if (T == 0) emit_weather_effect(151,0.0f,900.0f,1,-2);
            if (T % 180u == 0) emit_weather_effect(152,static_cast<float>(R(640)+320.0),1980.0f,1,1);
            if (T % 180u == 45) emit_weather_effect(153,static_cast<float>(R(640)+320.0),1980.0f,-1,1);
            if (T % 180u == 90) emit_weather_effect(154,static_cast<float>(R(640)+320.0),1980.0f,1,1);
            if (T % 180u == 135) emit_weather_effect(155,static_cast<float>(R(640)+320.0),1980.0f,-1,1);
        } else if (category == 0) {
            g_event_effect_state->target_background_red = 0.0f;
            g_event_effect_state->target_background_green = 0.0f;
            g_event_effect_state->target_background_blue = 0.0f;
            if (T == 0) {
                dispatch_indexed_event(SystemSoundSunshowerWeather);
                emit_weather_effect(81,0.0f,860.0f,1,1);
                emit_weather_effect(86,0.0f,0.0f,1,-1);
            }
            if (T % 240u == 0) emit_weather_effect(82,R(1280),900.0f,1,1);
            if (T % 240u == 60) emit_weather_effect(83,R(1280),900.0f,1,1);
            if (T % 240u == 120) emit_weather_effect(84,R(1280),900.0f,1,1);
            if (T % 240u == 180) emit_weather_effect(85,R(1280),900.0f,1,1);
        }
        break;
    case WEATHER_SPRINKLE:
        if (category == 2) {
            g_event_effect_state->target_background_red = -0.5f;
            g_event_effect_state->target_background_green = -0.5f;
            g_event_effect_state->target_background_blue = -0.0f;
            if (T == 0) emit_weather_effect(151,0.0f,900.0f,1,-2);
            if (T % 180u == 0) emit_weather_effect(152,static_cast<float>(R(640)+320.0),1980.0f,1,1);
            if (T % 180u == 45) emit_weather_effect(153,static_cast<float>(R(640)+320.0),1980.0f,-1,1);
            if (T % 180u == 90) emit_weather_effect(154,static_cast<float>(R(640)+320.0),1980.0f,1,1);
            if (T % 180u == 135) emit_weather_effect(155,static_cast<float>(R(640)+320.0),1980.0f,-1,1);
        } else if (category == 0) {
            if (T == 0) dispatch_indexed_event(SystemSoundRainWeather);
            g_event_effect_state->target_background_red = 0.0f;
            g_event_effect_state->target_background_green = 0.0f;
            g_event_effect_state->target_background_blue = 0.0f;
            if (T % 3u == 0) {
                if (static_cast<unsigned>(selector_random_roll(100)) <= 50)
                    emit_weather_effect(91,R(1280),static_cast<float>(R(320) + 960.0),1,1);
                else
                    emit_weather_effect(91,R(1280),static_cast<float>(R(320) + 960.0),-1,1);
            }
        }
        break;
    case WEATHER_FIRST_HIT_BOOST:
        if (category == 2) {
            g_event_effect_state->target_background_red = -0.5f;
            g_event_effect_state->target_background_green = -0.5f;
            g_event_effect_state->target_background_blue = -0.0f;
            if (T == 0) emit_weather_effect(151,0.0f,900.0f,1,-2);
            if (T % 180u == 0) emit_weather_effect(152,static_cast<float>(R(640)+320.0),1980.0f,1,1);
            if (T % 180u == 45) emit_weather_effect(153,static_cast<float>(R(640)+320.0),1980.0f,-1,1);
            if (T % 180u == 90) emit_weather_effect(154,static_cast<float>(R(640)+320.0),1980.0f,1,1);
            if (T % 180u == 135) emit_weather_effect(155,static_cast<float>(R(640)+320.0),1980.0f,-1,1);
        } else if (category == 0) {
            g_event_effect_state->target_background_red = 0.0f;
            g_event_effect_state->target_background_green = 0.0f;
            g_event_effect_state->target_background_blue = -0.15f;
            if (T == 0) {
                dispatch_indexed_event(SystemSoundWindWeather);
                emit_weather_effect(101,0.0f,-120.0f,1,1);
            }
        } else {
            g_event_effect_state->target_background_red = 0.0f;
            g_event_effect_state->target_background_green = 0.0f;
            g_event_effect_state->target_background_blue = 0.0f;
        }
        break;
    case WEATHER_WIND_AND_RAIN:
        if (category == 2) {
            g_event_effect_state->target_background_red = -0.5f;
            g_event_effect_state->target_background_green = -0.5f;
            g_event_effect_state->target_background_blue = -0.0f;
            if (T == 0) emit_weather_effect(151,0.0f,900.0f,1,-2);
            if (T % 180u == 0) emit_weather_effect(152,static_cast<float>(R(640)+320.0),1980.0f,1,1);
            if (T % 180u == 45) emit_weather_effect(153,static_cast<float>(R(640)+320.0),1980.0f,-1,1);
            if (T % 180u == 90) emit_weather_effect(154,static_cast<float>(R(640)+320.0),1980.0f,1,1);
            if (T % 180u == 135) emit_weather_effect(155,static_cast<float>(R(640)+320.0),1980.0f,-1,1);
        } else if (category == 0) {
            if (T == 0) dispatch_indexed_event(SystemSoundWindWeather);
            g_event_effect_state->target_background_red = -0.1f;
            g_event_effect_state->target_background_green = -0.1f;
            g_event_effect_state->target_background_blue = -0.1f;
            if (T % 20u == 0)
                emit_weather_effect(
                    111,
                    static_cast<float>(static_cast<unsigned>(selector_random_roll(640)) + 556u),
                    2400.0f, 1, 1);
        } else {
            g_event_effect_state->target_background_red = 0.0f;
            g_event_effect_state->target_background_green = 0.0f;
            g_event_effect_state->target_background_blue = 0.0f;
        }
        break;
    case WEATHER_MOUNTAIN_VAPOR:
        if (category == 2) {
            g_event_effect_state->target_background_red = -0.5f;
            g_event_effect_state->target_background_green = -0.5f;
            g_event_effect_state->target_background_blue = -0.0f;
            if (T == 0) emit_weather_effect(151,0.0f,900.0f,1,-2);
            if (T % 180u == 0) emit_weather_effect(152,static_cast<float>(R(640)+320.0),1980.0f,1,1);
            if (T % 180u == 45) emit_weather_effect(153,static_cast<float>(R(640)+320.0),1980.0f,-1,1);
            if (T % 180u == 90) emit_weather_effect(154,static_cast<float>(R(640)+320.0),1980.0f,1,1);
            if (T % 180u == 135) emit_weather_effect(155,static_cast<float>(R(640)+320.0),1980.0f,-1,1);
        } else if (category == 0) {
            if (T == 0) dispatch_indexed_event(SystemSoundWindWeather);
            g_event_effect_state->target_background_red = 0.0f;
            g_event_effect_state->target_background_green = 0.0f;
            g_event_effect_state->target_background_blue = 0.0f;
            if (T % 15u == 0) {
                emit_weather_effect(
                    121, static_cast<float>(-400.0 - R(128)),
                    static_cast<float>(static_cast<unsigned>(selector_random_roll(640)) - 180u), 1,
                    1);
            }
        } else {
            g_event_effect_state->target_background_red = 0.0f;
            g_event_effect_state->target_background_green = 0.0f;
            g_event_effect_state->target_background_blue = 0.0f;
        }
        break;
    case WEATHER_RIVER_MIST:
        if (category == 2) {
            g_event_effect_state->target_background_red = -0.5f;
            g_event_effect_state->target_background_green = -0.5f;
            g_event_effect_state->target_background_blue = -0.0f;
            if (T == 0) emit_weather_effect(151,0.0f,900.0f,1,-2);
            if (T % 180u == 0) emit_weather_effect(152,static_cast<float>(R(640)+320.0),1980.0f,1,1);
            if (T % 180u == 45) emit_weather_effect(153,static_cast<float>(R(640)+320.0),1980.0f,-1,1);
            if (T % 180u == 90) emit_weather_effect(154,static_cast<float>(R(640)+320.0),1980.0f,1,1);
            if (T % 180u == 135) emit_weather_effect(155,static_cast<float>(R(640)+320.0),1980.0f,-1,1);
        } else if (category == 0) {
            g_event_effect_state->target_background_red = -0.05f;
            g_event_effect_state->target_background_green = -0.05f;
            g_event_effect_state->target_background_blue = -0.05f;
            if (T == 0) emit_weather_effect(131,0.0f,-240.0f,1,1);
            if (T % 90u == 0) {
                if (static_cast<unsigned>(selector_random_roll(100)) <= 50)
                    emit_weather_effect(132,R(1600),-R(40),1,1);
                else
                    emit_weather_effect(132,R(1600),R(40),1,-1);
            }
        } else {
            g_event_effect_state->target_background_red = 0.0f;
            g_event_effect_state->target_background_green = 0.0f;
            g_event_effect_state->target_background_blue = 0.0f;
        }
        break;
    case WEATHER_TYPHOON:
        if (category == 2) {
            g_event_effect_state->target_background_red = -0.5f;
            g_event_effect_state->target_background_green = -0.5f;
            g_event_effect_state->target_background_blue = -0.0f;
            if (T == 0) emit_weather_effect(151,0.0f,900.0f,1,-2);
            if (T % 180u == 0) emit_weather_effect(152,static_cast<float>(R(640)+320.0),1980.0f,1,1);
            if (T % 180u == 45) emit_weather_effect(153,static_cast<float>(R(640)+320.0),1980.0f,-1,1);
            if (T % 180u == 90) emit_weather_effect(154,static_cast<float>(R(640)+320.0),1980.0f,1,1);
            if (T % 180u == 135) emit_weather_effect(155,static_cast<float>(R(640)+320.0),1980.0f,-1,1);
        } else if (category == 0) {
            if (T == 0) dispatch_indexed_event(SystemSoundWindWeather);
            g_event_effect_state->target_background_red = -0.2f;
            g_event_effect_state->target_background_green = -0.2f;
            g_event_effect_state->target_background_blue = -0.2f;
            if (T % 20u == 0)
                emit_weather_effect(
                    141,
                    static_cast<float>(static_cast<unsigned>(selector_random_roll(640)) + 556u),
                    2400.0f, 1, 1);
        } else {
            g_event_effect_state->target_background_red = 0.0f;
            g_event_effect_state->target_background_green = 0.0f;
            g_event_effect_state->target_background_blue = 0.0f;
        }
        break;
    case WEATHER_RANDOM:
        if (category == 0 || category == 2) {
            g_event_effect_state->target_background_red = -0.5f;
            g_event_effect_state->target_background_green = -0.5f;
            g_event_effect_state->target_background_blue = -0.0f;
            if (T == 0) emit_weather_effect(151,0.0f,900.0f,1,-2);
            if (T % 180u == 0) emit_weather_effect(152,static_cast<float>(R(640)+320.0),1980.0f,1,1);
            if (T % 180u == 45) emit_weather_effect(153,static_cast<float>(R(640)+320.0),1980.0f,-1,1);
            if (T % 180u == 90) emit_weather_effect(154,static_cast<float>(R(640)+320.0),1980.0f,1,1);
            if (T % 180u == 135) emit_weather_effect(155,static_cast<float>(R(640)+320.0),1980.0f,-1,1);
        } else {
            g_event_effect_state->target_background_red = 0.0f;
            g_event_effect_state->target_background_green = 0.0f;
            g_event_effect_state->target_background_blue = 0.0f;
        }
        break;
    case WEATHER_TENSHI_FINALE:
            g_event_effect_state->target_background_red = 0.0f;
            g_event_effect_state->target_background_green = 0.0f;
            g_event_effect_state->target_background_blue = 0.0f;
        break;
    }
}
}
