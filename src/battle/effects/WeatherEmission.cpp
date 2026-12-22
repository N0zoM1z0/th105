#include "battle/effects/EffectIds.hpp"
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
#define WEATHER_TICKS static_cast<unsigned>(g_event_runtime_zero)
#define RANDOM_FLOAT(n) static_cast<float>(static_cast<unsigned>(selector_random_roll(n)))
void __cdecl update_weather_emission(int weather_id)
{
    ++g_event_runtime_zero;
    if (g_event_runtime_state != weather_id) {
        g_event_runtime_state = weather_id;
        g_event_runtime_zero = 0;
    }
    short stage_weather = StageWeatherOpen;
    switch (static_cast<signed char>(g_battle_stage)) {
    case 4: case 6: case 14: case 16: stage_weather = StageWeatherSheltered; break;
    case 5: stage_weather = StageWeatherStage05; break;
    case 0: stage_weather = StageWeatherOpen; break;
    case 1: stage_weather = StageWeatherOpen; break;
    case 2: stage_weather = StageWeatherOpen; break;
    case 3: stage_weather = StageWeatherOpen; break;
    case 10: stage_weather = StageWeatherOpen; break;
    case 11: stage_weather = StageWeatherOpen; break;
    case 12: stage_weather = StageWeatherOpen; break;
    case 13: stage_weather = StageWeatherOpen; break;
    case 15: stage_weather = StageWeatherOpen; break;
    case 17: stage_weather = StageWeatherOpen; break;
    case 18: stage_weather = StageWeatherOpen; break;
    }
    switch (weather_id) {
    case WEATHER_NONE:
        g_event_effect_state->target_background_red = 0.0f;
        g_event_effect_state->target_background_green = 0.0f;
        g_event_effect_state->target_background_blue = 0.0f;
        break;
    case WEATHER_SUNNY:
        if (stage_weather == StageWeatherStage05) {
            g_event_effect_state->target_background_red = -0.5f;
            g_event_effect_state->target_background_green = -0.5f;
            g_event_effect_state->target_background_blue = -0.0f;
            if (WEATHER_TICKS == 0) emit_weather_effect(WeatherEffectStage05,0.0f,900.0f,1,-2);
            if (WEATHER_TICKS % 180u == 0) emit_weather_effect(WeatherEffectStage05 + 1,static_cast<float>(RANDOM_FLOAT(640)+320.0),1980.0f,1,1);
            if (WEATHER_TICKS % 180u == 45) emit_weather_effect(WeatherEffectStage05 + 2,static_cast<float>(RANDOM_FLOAT(640)+320.0),1980.0f,-1,1);
            if (WEATHER_TICKS % 180u == 90) emit_weather_effect(WeatherEffectStage05 + 3,static_cast<float>(RANDOM_FLOAT(640)+320.0),1980.0f,1,1);
            if (WEATHER_TICKS % 180u == 135) emit_weather_effect(WeatherEffectStage05 + 4,static_cast<float>(RANDOM_FLOAT(640)+320.0),1980.0f,-1,1);
        } else {
            g_event_effect_state->target_background_red = 0.0f;
            g_event_effect_state->target_background_green = 0.0f;
            g_event_effect_state->target_background_blue = 0.0f;
            if (WEATHER_TICKS == 0) emit_weather_effect(WeatherEffectSunny + 4,1280.0f,900.0f,1,1);
            if (stage_weather == StageWeatherOpen) {
                if (WEATHER_TICKS % 180u == 0) emit_weather_effect(WeatherEffectSunny,RANDOM_FLOAT(1280),900.0f,1,1);
                if (WEATHER_TICKS % 180u == 45) emit_weather_effect(WeatherEffectSunny + 1,RANDOM_FLOAT(1280),900.0f,1,1);
                if (WEATHER_TICKS % 180u == 90) emit_weather_effect(WeatherEffectSunny + 2,RANDOM_FLOAT(1280),900.0f,1,1);
                if (WEATHER_TICKS % 180u == 135) emit_weather_effect(WeatherEffectSunny + 3,RANDOM_FLOAT(1280),900.0f,1,1);
            }
        }
        break;
    case WEATHER_DRIZZLE:
        if (stage_weather == StageWeatherStage05) {
            g_event_effect_state->target_background_red = -0.5f;
            g_event_effect_state->target_background_green = -0.5f;
            g_event_effect_state->target_background_blue = -0.0f;
            if (WEATHER_TICKS == 0) emit_weather_effect(WeatherEffectStage05,0.0f,900.0f,1,-2);
            if (WEATHER_TICKS % 180u == 0) emit_weather_effect(WeatherEffectStage05 + 1,static_cast<float>(RANDOM_FLOAT(640)+320.0),1980.0f,1,1);
            if (WEATHER_TICKS % 180u == 45) emit_weather_effect(WeatherEffectStage05 + 2,static_cast<float>(RANDOM_FLOAT(640)+320.0),1980.0f,-1,1);
            if (WEATHER_TICKS % 180u == 90) emit_weather_effect(WeatherEffectStage05 + 3,static_cast<float>(RANDOM_FLOAT(640)+320.0),1980.0f,1,1);
            if (WEATHER_TICKS % 180u == 135) emit_weather_effect(WeatherEffectStage05 + 4,static_cast<float>(RANDOM_FLOAT(640)+320.0),1980.0f,-1,1);
        } else if (stage_weather == StageWeatherOpen) {
            if (WEATHER_TICKS == 0) dispatch_indexed_event(SystemSoundRainWeather);
            g_event_effect_state->target_background_red = 0.0f;
            g_event_effect_state->target_background_green = 0.0f;
            g_event_effect_state->target_background_blue = 0.0f;
            if (WEATHER_TICKS % 90u == 0) emit_weather_effect(WeatherEffectDrizzle,-RANDOM_FLOAT(480),1560.0f,1,1);
        }
        break;
    case WEATHER_CLOUDY:
        if (stage_weather == StageWeatherStage05) {
            g_event_effect_state->target_background_red = -0.5f;
            g_event_effect_state->target_background_green = -0.5f;
            g_event_effect_state->target_background_blue = -0.0f;
            if (WEATHER_TICKS == 0) emit_weather_effect(WeatherEffectStage05,0.0f,900.0f,1,-2);
            if (WEATHER_TICKS % 180u == 0) emit_weather_effect(WeatherEffectStage05 + 1,static_cast<float>(RANDOM_FLOAT(640)+320.0),1980.0f,1,1);
            if (WEATHER_TICKS % 180u == 45) emit_weather_effect(WeatherEffectStage05 + 2,static_cast<float>(RANDOM_FLOAT(640)+320.0),1980.0f,-1,1);
            if (WEATHER_TICKS % 180u == 90) emit_weather_effect(WeatherEffectStage05 + 3,static_cast<float>(RANDOM_FLOAT(640)+320.0),1980.0f,1,1);
            if (WEATHER_TICKS % 180u == 135) emit_weather_effect(WeatherEffectStage05 + 4,static_cast<float>(RANDOM_FLOAT(640)+320.0),1980.0f,-1,1);
        } else if (stage_weather == StageWeatherOpen) {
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
        if (stage_weather == StageWeatherStage05) {
            g_event_effect_state->target_background_red = -0.5f;
            g_event_effect_state->target_background_green = -0.5f;
            g_event_effect_state->target_background_blue = -0.0f;
            if (WEATHER_TICKS == 0) emit_weather_effect(WeatherEffectStage05,0.0f,900.0f,1,-2);
            if (WEATHER_TICKS % 180u == 0) emit_weather_effect(WeatherEffectStage05 + 1,static_cast<float>(RANDOM_FLOAT(640)+320.0),1980.0f,1,1);
            if (WEATHER_TICKS % 180u == 45) emit_weather_effect(WeatherEffectStage05 + 2,static_cast<float>(RANDOM_FLOAT(640)+320.0),1980.0f,-1,1);
            if (WEATHER_TICKS % 180u == 90) emit_weather_effect(WeatherEffectStage05 + 3,static_cast<float>(RANDOM_FLOAT(640)+320.0),1980.0f,1,1);
            if (WEATHER_TICKS % 180u == 135) emit_weather_effect(WeatherEffectStage05 + 4,static_cast<float>(RANDOM_FLOAT(640)+320.0),1980.0f,-1,1);
        } else {
            g_event_effect_state->target_background_red = 0.0f;
            g_event_effect_state->target_background_green = 0.0f;
            g_event_effect_state->target_background_blue = 0.0f;
        }
        break;
    case WEATHER_HAIL:
        if (stage_weather == StageWeatherStage05) {
            g_event_effect_state->target_background_red = -0.5f;
            g_event_effect_state->target_background_green = -0.5f;
            g_event_effect_state->target_background_blue = -0.0f;
            if (WEATHER_TICKS == 0) emit_weather_effect(WeatherEffectStage05,0.0f,900.0f,1,-2);
            if (WEATHER_TICKS % 180u == 0) emit_weather_effect(WeatherEffectStage05 + 1,static_cast<float>(RANDOM_FLOAT(640)+320.0),1980.0f,1,1);
            if (WEATHER_TICKS % 180u == 45) emit_weather_effect(WeatherEffectStage05 + 2,static_cast<float>(RANDOM_FLOAT(640)+320.0),1980.0f,-1,1);
            if (WEATHER_TICKS % 180u == 90) emit_weather_effect(WeatherEffectStage05 + 3,static_cast<float>(RANDOM_FLOAT(640)+320.0),1980.0f,1,1);
            if (WEATHER_TICKS % 180u == 135) emit_weather_effect(WeatherEffectStage05 + 4,static_cast<float>(RANDOM_FLOAT(640)+320.0),1980.0f,-1,1);
        } else if (stage_weather == StageWeatherOpen) {
            g_event_effect_state->target_background_red = -0.1f;
            g_event_effect_state->target_background_green = -0.1f;
            g_event_effect_state->target_background_blue = -0.1f;
            if (WEATHER_TICKS == 0) dispatch_indexed_event(SystemSoundHailWeather);
            if (WEATHER_TICKS % 4u == 0) {
                emit_weather_effect(WeatherEffectHail,static_cast<float>(RANDOM_FLOAT(1280)-480.0),static_cast<float>(1560.0 - RANDOM_FLOAT(280)),1,1);
            }
            if (WEATHER_TICKS % 4u == 2) {
                emit_weather_effect(WeatherEffectHail + 1,static_cast<float>(RANDOM_FLOAT(1280)-480.0),static_cast<float>(1560.0 - RANDOM_FLOAT(280)),1,-1);
            }
        } else {
            g_event_effect_state->target_background_red = 0.0f;
            g_event_effect_state->target_background_green = 0.0f;
            g_event_effect_state->target_background_blue = 0.0f;
        }
        break;
    case WEATHER_SPRING_HAZE:
        if (stage_weather == StageWeatherStage05) {
            g_event_effect_state->target_background_red = -0.5f;
            g_event_effect_state->target_background_green = -0.5f;
            g_event_effect_state->target_background_blue = -0.0f;
            if (WEATHER_TICKS == 0) emit_weather_effect(WeatherEffectStage05,0.0f,900.0f,1,-2);
            if (WEATHER_TICKS % 180u == 0) emit_weather_effect(WeatherEffectStage05 + 1,static_cast<float>(RANDOM_FLOAT(640)+320.0),1980.0f,1,1);
            if (WEATHER_TICKS % 180u == 45) emit_weather_effect(WeatherEffectStage05 + 2,static_cast<float>(RANDOM_FLOAT(640)+320.0),1980.0f,-1,1);
            if (WEATHER_TICKS % 180u == 90) emit_weather_effect(WeatherEffectStage05 + 3,static_cast<float>(RANDOM_FLOAT(640)+320.0),1980.0f,1,1);
            if (WEATHER_TICKS % 180u == 135) emit_weather_effect(WeatherEffectStage05 + 4,static_cast<float>(RANDOM_FLOAT(640)+320.0),1980.0f,-1,1);
        } else {
            g_event_effect_state->target_background_red = 0.0f;
            g_event_effect_state->target_background_green = 0.0f;
            g_event_effect_state->target_background_blue = 0.0f;
        }
        break;
    case WEATHER_HEAVY_FOG:
        if (stage_weather == StageWeatherStage05) {
            g_event_effect_state->target_background_red = -0.5f;
            g_event_effect_state->target_background_green = -0.5f;
            g_event_effect_state->target_background_blue = -0.0f;
            if (WEATHER_TICKS == 0) emit_weather_effect(WeatherEffectStage05,0.0f,900.0f,1,-2);
            if (WEATHER_TICKS % 180u == 0) emit_weather_effect(WeatherEffectStage05 + 1,static_cast<float>(RANDOM_FLOAT(640)+320.0),1980.0f,1,1);
            if (WEATHER_TICKS % 180u == 45) emit_weather_effect(WeatherEffectStage05 + 2,static_cast<float>(RANDOM_FLOAT(640)+320.0),1980.0f,-1,1);
            if (WEATHER_TICKS % 180u == 90) emit_weather_effect(WeatherEffectStage05 + 3,static_cast<float>(RANDOM_FLOAT(640)+320.0),1980.0f,1,1);
            if (WEATHER_TICKS % 180u == 135) emit_weather_effect(WeatherEffectStage05 + 4,static_cast<float>(RANDOM_FLOAT(640)+320.0),1980.0f,-1,1);
        } else if (stage_weather == StageWeatherOpen || g_battle_stage == 16) {
            g_event_effect_state->target_background_red = 0.05f;
            g_event_effect_state->target_background_green = 0.05f;
            g_event_effect_state->target_background_blue = 0.05f;
            if (WEATHER_TICKS == 0) emit_weather_effect(WeatherEffectHeavyFog,640.0f,-100.0f,1,1);
            if (WEATHER_TICKS % 30u == 0) {
                emit_weather_effect(WeatherEffectHeavyFog + 1,RANDOM_FLOAT(1280),RANDOM_FLOAT(480),1,1);
            }
            if (WEATHER_TICKS % 30u == 15) {
                emit_weather_effect(WeatherEffectHeavyFog + 2,RANDOM_FLOAT(1280),RANDOM_FLOAT(480),1,1);
            }
        } else {
            g_event_effect_state->target_background_red = 0.0f;
            g_event_effect_state->target_background_green = 0.0f;
            g_event_effect_state->target_background_blue = 0.0f;
        }
        break;
    case WEATHER_SNOW:
        if (stage_weather == StageWeatherStage05) {
            g_event_effect_state->target_background_red = -0.5f;
            g_event_effect_state->target_background_green = -0.5f;
            g_event_effect_state->target_background_blue = -0.0f;
            if (WEATHER_TICKS == 0) emit_weather_effect(WeatherEffectStage05,0.0f,900.0f,1,-2);
            if (WEATHER_TICKS % 180u == 0) emit_weather_effect(WeatherEffectStage05 + 1,static_cast<float>(RANDOM_FLOAT(640)+320.0),1980.0f,1,1);
            if (WEATHER_TICKS % 180u == 45) emit_weather_effect(WeatherEffectStage05 + 2,static_cast<float>(RANDOM_FLOAT(640)+320.0),1980.0f,-1,1);
            if (WEATHER_TICKS % 180u == 90) emit_weather_effect(WeatherEffectStage05 + 3,static_cast<float>(RANDOM_FLOAT(640)+320.0),1980.0f,1,1);
            if (WEATHER_TICKS % 180u == 135) emit_weather_effect(WeatherEffectStage05 + 4,static_cast<float>(RANDOM_FLOAT(640)+320.0),1980.0f,-1,1);
        } else if (stage_weather == StageWeatherOpen) {
            g_event_effect_state->target_background_red = -0.1f;
            g_event_effect_state->target_background_green = -0.1f;
            g_event_effect_state->target_background_blue = -0.1f;
            if (WEATHER_TICKS == 0) emit_weather_effect(WeatherEffectStage05,0.0f,900.0f,1,-2);
            if (WEATHER_TICKS % 6u == 0) {
                if (static_cast<unsigned>(selector_random_roll(100)) <= 50)
                    emit_weather_effect(WeatherEffectSnow,RANDOM_FLOAT(1280),static_cast<float>(RANDOM_FLOAT(640) + 480.0),1,1);
                else
                    emit_weather_effect(WeatherEffectSnow,RANDOM_FLOAT(1280),static_cast<float>(RANDOM_FLOAT(640) + 480.0),-1,1);
            }
            if (WEATHER_TICKS % 90u == 0) {
                emit_weather_effect(WeatherEffectSnow + 1,RANDOM_FLOAT(1280),static_cast<float>(RANDOM_FLOAT(640) + 480.0),1,1);
            }
        } else {
            g_event_effect_state->target_background_red = 0.0f;
            g_event_effect_state->target_background_green = 0.0f;
            g_event_effect_state->target_background_blue = 0.0f;
        }
        break;
    case WEATHER_SUNSHOWER:
        if (stage_weather == StageWeatherStage05) {
            g_event_effect_state->target_background_red = -0.5f;
            g_event_effect_state->target_background_green = -0.5f;
            g_event_effect_state->target_background_blue = -0.0f;
            if (WEATHER_TICKS == 0) emit_weather_effect(WeatherEffectStage05,0.0f,900.0f,1,-2);
            if (WEATHER_TICKS % 180u == 0) emit_weather_effect(WeatherEffectStage05 + 1,static_cast<float>(RANDOM_FLOAT(640)+320.0),1980.0f,1,1);
            if (WEATHER_TICKS % 180u == 45) emit_weather_effect(WeatherEffectStage05 + 2,static_cast<float>(RANDOM_FLOAT(640)+320.0),1980.0f,-1,1);
            if (WEATHER_TICKS % 180u == 90) emit_weather_effect(WeatherEffectStage05 + 3,static_cast<float>(RANDOM_FLOAT(640)+320.0),1980.0f,1,1);
            if (WEATHER_TICKS % 180u == 135) emit_weather_effect(WeatherEffectStage05 + 4,static_cast<float>(RANDOM_FLOAT(640)+320.0),1980.0f,-1,1);
        } else if (stage_weather == StageWeatherOpen) {
            g_event_effect_state->target_background_red = 0.0f;
            g_event_effect_state->target_background_green = 0.0f;
            g_event_effect_state->target_background_blue = 0.0f;
            if (WEATHER_TICKS == 0) {
                dispatch_indexed_event(SystemSoundSunshowerWeather);
                emit_weather_effect(WeatherEffectSunshower,0.0f,860.0f,1,1);
                emit_weather_effect(WeatherEffectSunshower + 5,0.0f,0.0f,1,-1);
            }
            if (WEATHER_TICKS % 240u == 0) emit_weather_effect(WeatherEffectSunshower + 1,RANDOM_FLOAT(1280),900.0f,1,1);
            if (WEATHER_TICKS % 240u == 60) emit_weather_effect(WeatherEffectSunshower + 2,RANDOM_FLOAT(1280),900.0f,1,1);
            if (WEATHER_TICKS % 240u == 120) emit_weather_effect(WeatherEffectSunshower + 3,RANDOM_FLOAT(1280),900.0f,1,1);
            if (WEATHER_TICKS % 240u == 180) emit_weather_effect(WeatherEffectSunshower + 4,RANDOM_FLOAT(1280),900.0f,1,1);
        }
        break;
    case WEATHER_SPRINKLE:
        if (stage_weather == StageWeatherStage05) {
            g_event_effect_state->target_background_red = -0.5f;
            g_event_effect_state->target_background_green = -0.5f;
            g_event_effect_state->target_background_blue = -0.0f;
            if (WEATHER_TICKS == 0) emit_weather_effect(WeatherEffectStage05,0.0f,900.0f,1,-2);
            if (WEATHER_TICKS % 180u == 0) emit_weather_effect(WeatherEffectStage05 + 1,static_cast<float>(RANDOM_FLOAT(640)+320.0),1980.0f,1,1);
            if (WEATHER_TICKS % 180u == 45) emit_weather_effect(WeatherEffectStage05 + 2,static_cast<float>(RANDOM_FLOAT(640)+320.0),1980.0f,-1,1);
            if (WEATHER_TICKS % 180u == 90) emit_weather_effect(WeatherEffectStage05 + 3,static_cast<float>(RANDOM_FLOAT(640)+320.0),1980.0f,1,1);
            if (WEATHER_TICKS % 180u == 135) emit_weather_effect(WeatherEffectStage05 + 4,static_cast<float>(RANDOM_FLOAT(640)+320.0),1980.0f,-1,1);
        } else if (stage_weather == StageWeatherOpen) {
            if (WEATHER_TICKS == 0) dispatch_indexed_event(SystemSoundRainWeather);
            g_event_effect_state->target_background_red = 0.0f;
            g_event_effect_state->target_background_green = 0.0f;
            g_event_effect_state->target_background_blue = 0.0f;
            if (WEATHER_TICKS % 3u == 0) {
                if (static_cast<unsigned>(selector_random_roll(100)) <= 50)
                    emit_weather_effect(WeatherEffectSprinkle,RANDOM_FLOAT(1280),static_cast<float>(RANDOM_FLOAT(320) + 960.0),1,1);
                else
                    emit_weather_effect(WeatherEffectSprinkle,RANDOM_FLOAT(1280),static_cast<float>(RANDOM_FLOAT(320) + 960.0),-1,1);
            }
        }
        break;
    case WEATHER_FIRST_HIT_BOOST:
        if (stage_weather == StageWeatherStage05) {
            g_event_effect_state->target_background_red = -0.5f;
            g_event_effect_state->target_background_green = -0.5f;
            g_event_effect_state->target_background_blue = -0.0f;
            if (WEATHER_TICKS == 0) emit_weather_effect(WeatherEffectStage05,0.0f,900.0f,1,-2);
            if (WEATHER_TICKS % 180u == 0) emit_weather_effect(WeatherEffectStage05 + 1,static_cast<float>(RANDOM_FLOAT(640)+320.0),1980.0f,1,1);
            if (WEATHER_TICKS % 180u == 45) emit_weather_effect(WeatherEffectStage05 + 2,static_cast<float>(RANDOM_FLOAT(640)+320.0),1980.0f,-1,1);
            if (WEATHER_TICKS % 180u == 90) emit_weather_effect(WeatherEffectStage05 + 3,static_cast<float>(RANDOM_FLOAT(640)+320.0),1980.0f,1,1);
            if (WEATHER_TICKS % 180u == 135) emit_weather_effect(WeatherEffectStage05 + 4,static_cast<float>(RANDOM_FLOAT(640)+320.0),1980.0f,-1,1);
        } else if (stage_weather == StageWeatherOpen) {
            g_event_effect_state->target_background_red = 0.0f;
            g_event_effect_state->target_background_green = 0.0f;
            g_event_effect_state->target_background_blue = -0.15f;
            if (WEATHER_TICKS == 0) {
                dispatch_indexed_event(SystemSoundWindWeather);
                emit_weather_effect(WeatherEffectFirstHitBoost,0.0f,-120.0f,1,1);
            }
        } else {
            g_event_effect_state->target_background_red = 0.0f;
            g_event_effect_state->target_background_green = 0.0f;
            g_event_effect_state->target_background_blue = 0.0f;
        }
        break;
    case WEATHER_WIND_AND_RAIN:
        if (stage_weather == StageWeatherStage05) {
            g_event_effect_state->target_background_red = -0.5f;
            g_event_effect_state->target_background_green = -0.5f;
            g_event_effect_state->target_background_blue = -0.0f;
            if (WEATHER_TICKS == 0) emit_weather_effect(WeatherEffectStage05,0.0f,900.0f,1,-2);
            if (WEATHER_TICKS % 180u == 0) emit_weather_effect(WeatherEffectStage05 + 1,static_cast<float>(RANDOM_FLOAT(640)+320.0),1980.0f,1,1);
            if (WEATHER_TICKS % 180u == 45) emit_weather_effect(WeatherEffectStage05 + 2,static_cast<float>(RANDOM_FLOAT(640)+320.0),1980.0f,-1,1);
            if (WEATHER_TICKS % 180u == 90) emit_weather_effect(WeatherEffectStage05 + 3,static_cast<float>(RANDOM_FLOAT(640)+320.0),1980.0f,1,1);
            if (WEATHER_TICKS % 180u == 135) emit_weather_effect(WeatherEffectStage05 + 4,static_cast<float>(RANDOM_FLOAT(640)+320.0),1980.0f,-1,1);
        } else if (stage_weather == StageWeatherOpen) {
            if (WEATHER_TICKS == 0) dispatch_indexed_event(SystemSoundWindWeather);
            g_event_effect_state->target_background_red = -0.1f;
            g_event_effect_state->target_background_green = -0.1f;
            g_event_effect_state->target_background_blue = -0.1f;
            if (WEATHER_TICKS % 20u == 0)
                emit_weather_effect(
                    WeatherEffectWindAndRain,
                    static_cast<float>(static_cast<unsigned>(selector_random_roll(640)) + 556u),
                    2400.0f, 1, 1);
        } else {
            g_event_effect_state->target_background_red = 0.0f;
            g_event_effect_state->target_background_green = 0.0f;
            g_event_effect_state->target_background_blue = 0.0f;
        }
        break;
    case WEATHER_MOUNTAIN_VAPOR:
        if (stage_weather == StageWeatherStage05) {
            g_event_effect_state->target_background_red = -0.5f;
            g_event_effect_state->target_background_green = -0.5f;
            g_event_effect_state->target_background_blue = -0.0f;
            if (WEATHER_TICKS == 0) emit_weather_effect(WeatherEffectStage05,0.0f,900.0f,1,-2);
            if (WEATHER_TICKS % 180u == 0) emit_weather_effect(WeatherEffectStage05 + 1,static_cast<float>(RANDOM_FLOAT(640)+320.0),1980.0f,1,1);
            if (WEATHER_TICKS % 180u == 45) emit_weather_effect(WeatherEffectStage05 + 2,static_cast<float>(RANDOM_FLOAT(640)+320.0),1980.0f,-1,1);
            if (WEATHER_TICKS % 180u == 90) emit_weather_effect(WeatherEffectStage05 + 3,static_cast<float>(RANDOM_FLOAT(640)+320.0),1980.0f,1,1);
            if (WEATHER_TICKS % 180u == 135) emit_weather_effect(WeatherEffectStage05 + 4,static_cast<float>(RANDOM_FLOAT(640)+320.0),1980.0f,-1,1);
        } else if (stage_weather == StageWeatherOpen) {
            if (WEATHER_TICKS == 0) dispatch_indexed_event(SystemSoundWindWeather);
            g_event_effect_state->target_background_red = 0.0f;
            g_event_effect_state->target_background_green = 0.0f;
            g_event_effect_state->target_background_blue = 0.0f;
            if (WEATHER_TICKS % 15u == 0) {
                emit_weather_effect(
                    WeatherEffectMountainVapor, static_cast<float>(-400.0 - RANDOM_FLOAT(128)),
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
        if (stage_weather == StageWeatherStage05) {
            g_event_effect_state->target_background_red = -0.5f;
            g_event_effect_state->target_background_green = -0.5f;
            g_event_effect_state->target_background_blue = -0.0f;
            if (WEATHER_TICKS == 0) emit_weather_effect(WeatherEffectStage05,0.0f,900.0f,1,-2);
            if (WEATHER_TICKS % 180u == 0) emit_weather_effect(WeatherEffectStage05 + 1,static_cast<float>(RANDOM_FLOAT(640)+320.0),1980.0f,1,1);
            if (WEATHER_TICKS % 180u == 45) emit_weather_effect(WeatherEffectStage05 + 2,static_cast<float>(RANDOM_FLOAT(640)+320.0),1980.0f,-1,1);
            if (WEATHER_TICKS % 180u == 90) emit_weather_effect(WeatherEffectStage05 + 3,static_cast<float>(RANDOM_FLOAT(640)+320.0),1980.0f,1,1);
            if (WEATHER_TICKS % 180u == 135) emit_weather_effect(WeatherEffectStage05 + 4,static_cast<float>(RANDOM_FLOAT(640)+320.0),1980.0f,-1,1);
        } else if (stage_weather == StageWeatherOpen) {
            g_event_effect_state->target_background_red = -0.05f;
            g_event_effect_state->target_background_green = -0.05f;
            g_event_effect_state->target_background_blue = -0.05f;
            if (WEATHER_TICKS == 0) emit_weather_effect(WeatherEffectRiverMist,0.0f,-240.0f,1,1);
            if (WEATHER_TICKS % 90u == 0) {
                if (static_cast<unsigned>(selector_random_roll(100)) <= 50)
                    emit_weather_effect(WeatherEffectRiverMist + 1,RANDOM_FLOAT(1600),-RANDOM_FLOAT(40),1,1);
                else
                    emit_weather_effect(WeatherEffectRiverMist + 1,RANDOM_FLOAT(1600),RANDOM_FLOAT(40),1,-1);
            }
        } else {
            g_event_effect_state->target_background_red = 0.0f;
            g_event_effect_state->target_background_green = 0.0f;
            g_event_effect_state->target_background_blue = 0.0f;
        }
        break;
    case WEATHER_TYPHOON:
        if (stage_weather == StageWeatherStage05) {
            g_event_effect_state->target_background_red = -0.5f;
            g_event_effect_state->target_background_green = -0.5f;
            g_event_effect_state->target_background_blue = -0.0f;
            if (WEATHER_TICKS == 0) emit_weather_effect(WeatherEffectStage05,0.0f,900.0f,1,-2);
            if (WEATHER_TICKS % 180u == 0) emit_weather_effect(WeatherEffectStage05 + 1,static_cast<float>(RANDOM_FLOAT(640)+320.0),1980.0f,1,1);
            if (WEATHER_TICKS % 180u == 45) emit_weather_effect(WeatherEffectStage05 + 2,static_cast<float>(RANDOM_FLOAT(640)+320.0),1980.0f,-1,1);
            if (WEATHER_TICKS % 180u == 90) emit_weather_effect(WeatherEffectStage05 + 3,static_cast<float>(RANDOM_FLOAT(640)+320.0),1980.0f,1,1);
            if (WEATHER_TICKS % 180u == 135) emit_weather_effect(WeatherEffectStage05 + 4,static_cast<float>(RANDOM_FLOAT(640)+320.0),1980.0f,-1,1);
        } else if (stage_weather == StageWeatherOpen) {
            if (WEATHER_TICKS == 0) dispatch_indexed_event(SystemSoundWindWeather);
            g_event_effect_state->target_background_red = -0.2f;
            g_event_effect_state->target_background_green = -0.2f;
            g_event_effect_state->target_background_blue = -0.2f;
            if (WEATHER_TICKS % 20u == 0)
                emit_weather_effect(
                    WeatherEffectTyphoon,
                    static_cast<float>(static_cast<unsigned>(selector_random_roll(640)) + 556u),
                    2400.0f, 1, 1);
        } else {
            g_event_effect_state->target_background_red = 0.0f;
            g_event_effect_state->target_background_green = 0.0f;
            g_event_effect_state->target_background_blue = 0.0f;
        }
        break;
    case WEATHER_RANDOM:
        if (stage_weather == StageWeatherOpen || stage_weather == StageWeatherStage05) {
            g_event_effect_state->target_background_red = -0.5f;
            g_event_effect_state->target_background_green = -0.5f;
            g_event_effect_state->target_background_blue = -0.0f;
            if (WEATHER_TICKS == 0) emit_weather_effect(WeatherEffectStage05,0.0f,900.0f,1,-2);
            if (WEATHER_TICKS % 180u == 0) emit_weather_effect(WeatherEffectStage05 + 1,static_cast<float>(RANDOM_FLOAT(640)+320.0),1980.0f,1,1);
            if (WEATHER_TICKS % 180u == 45) emit_weather_effect(WeatherEffectStage05 + 2,static_cast<float>(RANDOM_FLOAT(640)+320.0),1980.0f,-1,1);
            if (WEATHER_TICKS % 180u == 90) emit_weather_effect(WeatherEffectStage05 + 3,static_cast<float>(RANDOM_FLOAT(640)+320.0),1980.0f,1,1);
            if (WEATHER_TICKS % 180u == 135) emit_weather_effect(WeatherEffectStage05 + 4,static_cast<float>(RANDOM_FLOAT(640)+320.0),1980.0f,-1,1);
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
