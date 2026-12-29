#include "battle/effects/EffectIds.hpp"
#include "battle/effects/WeatherScenery.hpp"
#include "battle/WeatherIds.hpp"
#include "audio/SystemSounds.hpp"
#include "battle/BattleState.hpp"
#include "battle/collision/OutcomeRandom.hpp"
#include "battle/effects/EffectGlobalCalls.hpp"
#include "battle/effects/WeatherEmission.hpp"
#include "characters/ScriptRandom.hpp"
#include "battle/StageIds.hpp"
class WeatherEffectObject;
namespace th105 {
void __cdecl update_weather_emission(int weather_id)
{
    ++g_scenery_weather_frames;
    if (g_scenery_weather != weather_id) {
        g_scenery_weather = weather_id;
        g_scenery_weather_frames = 0;
    }
    short stage_weather = StageWeatherOpen;
    switch (static_cast<signed char>(g_battle_stage)) {
    case StageSeaOfClouds:
    case StageAboveTheSky:
    case StageScarletLibrary:
    case StageScarletLobby:
        stage_weather = StageWeatherSheltered;
        break;
    case StageBhavaAgra:
        stage_weather = StageWeatherAurora;
        break;
    case StageCollapsedShrine:
        stage_weather = StageWeatherOpen;
        break;
    case StageForestOfMagic:
        stage_weather = StageWeatherOpen;
        break;
    case StageGenbuRavine:
        stage_weather = StageWeatherOpen;
        break;
    case StageYoukaiMountain:
        stage_weather = StageWeatherOpen;
        break;
    case StageHakureiShrine:
        stage_weather = StageWeatherOpen;
        break;
    case StageKirisameMagicShop:
        stage_weather = StageWeatherOpen;
        break;
    case StageScarletClockTower:
        stage_weather = StageWeatherOpen;
        break;
    case StageForestOfDolls:
        stage_weather = StageWeatherOpen;
        break;
    case StageNetherworld:
        stage_weather = StageWeatherOpen;
        break;
    case StageHakugyokurouGarden:
        stage_weather = StageWeatherOpen;
        break;
    case StageBambooForest:
        stage_weather = StageWeatherOpen;
        break;
    }
    switch (weather_id) {
    case WEATHER_NONE:
        g_weather_scenery->target_background_red = 0.0f;
        g_weather_scenery->target_background_green = 0.0f;
        g_weather_scenery->target_background_blue = 0.0f;
        break;
    case WEATHER_SUNNY:
        if (stage_weather == StageWeatherAurora) {
            g_weather_scenery->target_background_red = -0.5f;
            g_weather_scenery->target_background_green = -0.5f;
            g_weather_scenery->target_background_blue = -0.0f;
            if (g_scenery_weather_frames == 0)
                emit_weather_effect(WeatherEffectAurora, 0.0f, 900.0f, 1, -2);
            if (g_scenery_weather_frames % 180u == 0)
                emit_weather_effect(WeatherEffectAurora + 1, RANDOM_FLOAT(640) + 320.0, 1980.0f, 1,
                                    1);
            if (g_scenery_weather_frames % 180u == 45)
                emit_weather_effect(WeatherEffectAurora + 2, RANDOM_FLOAT(640) + 320.0, 1980.0f, -1,
                                    1);
            if (g_scenery_weather_frames % 180u == 90)
                emit_weather_effect(WeatherEffectAurora + 3, RANDOM_FLOAT(640) + 320.0, 1980.0f, 1,
                                    1);
            if (g_scenery_weather_frames % 180u == 135)
                emit_weather_effect(WeatherEffectAurora + 4, RANDOM_FLOAT(640) + 320.0, 1980.0f, -1,
                                    1);
        } else {
            g_weather_scenery->target_background_red = 0.0f;
            g_weather_scenery->target_background_green = 0.0f;
            g_weather_scenery->target_background_blue = 0.0f;
            if (g_scenery_weather_frames == 0)
                emit_weather_effect(WeatherEffectSunny + 4, 1280.0f, 900.0f, 1, 1);
            if (stage_weather == StageWeatherOpen) {
                if (g_scenery_weather_frames % 180u == 0)
                    emit_weather_effect(WeatherEffectSunny, RANDOM_FLOAT(1280), 900.0f, 1, 1);
                if (g_scenery_weather_frames % 180u == 45)
                    emit_weather_effect(WeatherEffectSunny + 1, RANDOM_FLOAT(1280), 900.0f, 1, 1);
                if (g_scenery_weather_frames % 180u == 90)
                    emit_weather_effect(WeatherEffectSunny + 2, RANDOM_FLOAT(1280), 900.0f, 1, 1);
                if (g_scenery_weather_frames % 180u == 135)
                    emit_weather_effect(WeatherEffectSunny + 3, RANDOM_FLOAT(1280), 900.0f, 1, 1);
            }
        }
        break;
    case WEATHER_DRIZZLE:
        if (stage_weather == StageWeatherAurora) {
            g_weather_scenery->target_background_red = -0.5f;
            g_weather_scenery->target_background_green = -0.5f;
            g_weather_scenery->target_background_blue = -0.0f;
            if (g_scenery_weather_frames == 0)
                emit_weather_effect(WeatherEffectAurora, 0.0f, 900.0f, 1, -2);
            if (g_scenery_weather_frames % 180u == 0)
                emit_weather_effect(WeatherEffectAurora + 1, RANDOM_FLOAT(640) + 320.0, 1980.0f, 1,
                                    1);
            if (g_scenery_weather_frames % 180u == 45)
                emit_weather_effect(WeatherEffectAurora + 2, RANDOM_FLOAT(640) + 320.0, 1980.0f, -1,
                                    1);
            if (g_scenery_weather_frames % 180u == 90)
                emit_weather_effect(WeatherEffectAurora + 3, RANDOM_FLOAT(640) + 320.0, 1980.0f, 1,
                                    1);
            if (g_scenery_weather_frames % 180u == 135)
                emit_weather_effect(WeatherEffectAurora + 4, RANDOM_FLOAT(640) + 320.0, 1980.0f, -1,
                                    1);
        } else if (stage_weather == StageWeatherOpen) {
            if (g_scenery_weather_frames == 0)
                play_system_sound(SystemSoundRainWeather);
            g_weather_scenery->target_background_red = 0.0f;
            g_weather_scenery->target_background_green = 0.0f;
            g_weather_scenery->target_background_blue = 0.0f;
            if (g_scenery_weather_frames % 90u == 0)
                emit_weather_effect(WeatherEffectDrizzle, -RANDOM_FLOAT(480), 1560.0f, 1, 1);
        }
        break;
    case WEATHER_CLOUDY:
        if (stage_weather == StageWeatherAurora) {
            g_weather_scenery->target_background_red = -0.5f;
            g_weather_scenery->target_background_green = -0.5f;
            g_weather_scenery->target_background_blue = -0.0f;
            if (g_scenery_weather_frames == 0)
                emit_weather_effect(WeatherEffectAurora, 0.0f, 900.0f, 1, -2);
            if (g_scenery_weather_frames % 180u == 0)
                emit_weather_effect(WeatherEffectAurora + 1, RANDOM_FLOAT(640) + 320.0, 1980.0f, 1,
                                    1);
            if (g_scenery_weather_frames % 180u == 45)
                emit_weather_effect(WeatherEffectAurora + 2, RANDOM_FLOAT(640) + 320.0, 1980.0f, -1,
                                    1);
            if (g_scenery_weather_frames % 180u == 90)
                emit_weather_effect(WeatherEffectAurora + 3, RANDOM_FLOAT(640) + 320.0, 1980.0f, 1,
                                    1);
            if (g_scenery_weather_frames % 180u == 135)
                emit_weather_effect(WeatherEffectAurora + 4, RANDOM_FLOAT(640) + 320.0, 1980.0f, -1,
                                    1);
        } else if (stage_weather == StageWeatherOpen) {
            g_weather_scenery->target_background_red = -0.03f;
            g_weather_scenery->target_background_green = -0.03f;
            g_weather_scenery->target_background_blue = -0.03f;
        } else {
            g_weather_scenery->target_background_red = 0.0f;
            g_weather_scenery->target_background_green = 0.0f;
            g_weather_scenery->target_background_blue = 0.0f;
        }
        break;
    case WEATHER_BLUE_SKY:
        if (stage_weather == StageWeatherAurora) {
            g_weather_scenery->target_background_red = -0.5f;
            g_weather_scenery->target_background_green = -0.5f;
            g_weather_scenery->target_background_blue = -0.0f;
            if (g_scenery_weather_frames == 0)
                emit_weather_effect(WeatherEffectAurora, 0.0f, 900.0f, 1, -2);
            if (g_scenery_weather_frames % 180u == 0)
                emit_weather_effect(WeatherEffectAurora + 1, RANDOM_FLOAT(640) + 320.0, 1980.0f, 1,
                                    1);
            if (g_scenery_weather_frames % 180u == 45)
                emit_weather_effect(WeatherEffectAurora + 2, RANDOM_FLOAT(640) + 320.0, 1980.0f, -1,
                                    1);
            if (g_scenery_weather_frames % 180u == 90)
                emit_weather_effect(WeatherEffectAurora + 3, RANDOM_FLOAT(640) + 320.0, 1980.0f, 1,
                                    1);
            if (g_scenery_weather_frames % 180u == 135)
                emit_weather_effect(WeatherEffectAurora + 4, RANDOM_FLOAT(640) + 320.0, 1980.0f, -1,
                                    1);
        } else {
            g_weather_scenery->target_background_red = 0.0f;
            g_weather_scenery->target_background_green = 0.0f;
            g_weather_scenery->target_background_blue = 0.0f;
        }
        break;
    case WEATHER_HAIL:
        if (stage_weather == StageWeatherAurora) {
            g_weather_scenery->target_background_red = -0.5f;
            g_weather_scenery->target_background_green = -0.5f;
            g_weather_scenery->target_background_blue = -0.0f;
            if (g_scenery_weather_frames == 0)
                emit_weather_effect(WeatherEffectAurora, 0.0f, 900.0f, 1, -2);
            if (g_scenery_weather_frames % 180u == 0)
                emit_weather_effect(WeatherEffectAurora + 1, RANDOM_FLOAT(640) + 320.0, 1980.0f, 1,
                                    1);
            if (g_scenery_weather_frames % 180u == 45)
                emit_weather_effect(WeatherEffectAurora + 2, RANDOM_FLOAT(640) + 320.0, 1980.0f, -1,
                                    1);
            if (g_scenery_weather_frames % 180u == 90)
                emit_weather_effect(WeatherEffectAurora + 3, RANDOM_FLOAT(640) + 320.0, 1980.0f, 1,
                                    1);
            if (g_scenery_weather_frames % 180u == 135)
                emit_weather_effect(WeatherEffectAurora + 4, RANDOM_FLOAT(640) + 320.0, 1980.0f, -1,
                                    1);
        } else if (stage_weather == StageWeatherOpen) {
            g_weather_scenery->target_background_red = -0.1f;
            g_weather_scenery->target_background_green = -0.1f;
            g_weather_scenery->target_background_blue = -0.1f;
            if (g_scenery_weather_frames == 0)
                play_system_sound(SystemSoundHailWeather);
            if (g_scenery_weather_frames % 4u == 0) {
                emit_weather_effect(WeatherEffectHail, RANDOM_FLOAT(1280) - 480.0,
                                    1560.0 - RANDOM_FLOAT(280), 1, 1);
            }
            if (g_scenery_weather_frames % 4u == 2) {
                emit_weather_effect(WeatherEffectHail + 1, RANDOM_FLOAT(1280) - 480.0,
                                    1560.0 - RANDOM_FLOAT(280), 1, -1);
            }
        } else {
            g_weather_scenery->target_background_red = 0.0f;
            g_weather_scenery->target_background_green = 0.0f;
            g_weather_scenery->target_background_blue = 0.0f;
        }
        break;
    case WEATHER_SPRING_HAZE:
        if (stage_weather == StageWeatherAurora) {
            g_weather_scenery->target_background_red = -0.5f;
            g_weather_scenery->target_background_green = -0.5f;
            g_weather_scenery->target_background_blue = -0.0f;
            if (g_scenery_weather_frames == 0)
                emit_weather_effect(WeatherEffectAurora, 0.0f, 900.0f, 1, -2);
            if (g_scenery_weather_frames % 180u == 0)
                emit_weather_effect(WeatherEffectAurora + 1, RANDOM_FLOAT(640) + 320.0, 1980.0f, 1,
                                    1);
            if (g_scenery_weather_frames % 180u == 45)
                emit_weather_effect(WeatherEffectAurora + 2, RANDOM_FLOAT(640) + 320.0, 1980.0f, -1,
                                    1);
            if (g_scenery_weather_frames % 180u == 90)
                emit_weather_effect(WeatherEffectAurora + 3, RANDOM_FLOAT(640) + 320.0, 1980.0f, 1,
                                    1);
            if (g_scenery_weather_frames % 180u == 135)
                emit_weather_effect(WeatherEffectAurora + 4, RANDOM_FLOAT(640) + 320.0, 1980.0f, -1,
                                    1);
        } else {
            g_weather_scenery->target_background_red = 0.0f;
            g_weather_scenery->target_background_green = 0.0f;
            g_weather_scenery->target_background_blue = 0.0f;
        }
        break;
    case WEATHER_HEAVY_FOG:
        if (stage_weather == StageWeatherAurora) {
            g_weather_scenery->target_background_red = -0.5f;
            g_weather_scenery->target_background_green = -0.5f;
            g_weather_scenery->target_background_blue = -0.0f;
            if (g_scenery_weather_frames == 0)
                emit_weather_effect(WeatherEffectAurora, 0.0f, 900.0f, 1, -2);
            if (g_scenery_weather_frames % 180u == 0)
                emit_weather_effect(WeatherEffectAurora + 1, RANDOM_FLOAT(640) + 320.0, 1980.0f, 1,
                                    1);
            if (g_scenery_weather_frames % 180u == 45)
                emit_weather_effect(WeatherEffectAurora + 2, RANDOM_FLOAT(640) + 320.0, 1980.0f, -1,
                                    1);
            if (g_scenery_weather_frames % 180u == 90)
                emit_weather_effect(WeatherEffectAurora + 3, RANDOM_FLOAT(640) + 320.0, 1980.0f, 1,
                                    1);
            if (g_scenery_weather_frames % 180u == 135)
                emit_weather_effect(WeatherEffectAurora + 4, RANDOM_FLOAT(640) + 320.0, 1980.0f, -1,
                                    1);
        } else if (stage_weather == StageWeatherOpen || g_battle_stage == StageScarletLobby) {
            g_weather_scenery->target_background_red = 0.05f;
            g_weather_scenery->target_background_green = 0.05f;
            g_weather_scenery->target_background_blue = 0.05f;
            if (g_scenery_weather_frames == 0)
                emit_weather_effect(WeatherEffectHeavyFog, 640.0f, -100.0f, 1, 1);
            if (g_scenery_weather_frames % 30u == 0) {
                emit_weather_effect(WeatherEffectHeavyFog + 1, RANDOM_FLOAT(1280),
                                    RANDOM_FLOAT(480), 1, 1);
            }
            if (g_scenery_weather_frames % 30u == 15) {
                emit_weather_effect(WeatherEffectHeavyFog + 2, RANDOM_FLOAT(1280),
                                    RANDOM_FLOAT(480), 1, 1);
            }
        } else {
            g_weather_scenery->target_background_red = 0.0f;
            g_weather_scenery->target_background_green = 0.0f;
            g_weather_scenery->target_background_blue = 0.0f;
        }
        break;
    case WEATHER_SNOW:
        if (stage_weather == StageWeatherAurora) {
            g_weather_scenery->target_background_red = -0.5f;
            g_weather_scenery->target_background_green = -0.5f;
            g_weather_scenery->target_background_blue = -0.0f;
            if (g_scenery_weather_frames == 0)
                emit_weather_effect(WeatherEffectAurora, 0.0f, 900.0f, 1, -2);
            if (g_scenery_weather_frames % 180u == 0)
                emit_weather_effect(WeatherEffectAurora + 1, RANDOM_FLOAT(640) + 320.0, 1980.0f, 1,
                                    1);
            if (g_scenery_weather_frames % 180u == 45)
                emit_weather_effect(WeatherEffectAurora + 2, RANDOM_FLOAT(640) + 320.0, 1980.0f, -1,
                                    1);
            if (g_scenery_weather_frames % 180u == 90)
                emit_weather_effect(WeatherEffectAurora + 3, RANDOM_FLOAT(640) + 320.0, 1980.0f, 1,
                                    1);
            if (g_scenery_weather_frames % 180u == 135)
                emit_weather_effect(WeatherEffectAurora + 4, RANDOM_FLOAT(640) + 320.0, 1980.0f, -1,
                                    1);
        } else if (stage_weather == StageWeatherOpen) {
            g_weather_scenery->target_background_red = -0.1f;
            g_weather_scenery->target_background_green = -0.1f;
            g_weather_scenery->target_background_blue = -0.1f;
            if (g_scenery_weather_frames == 0)
                emit_weather_effect(WeatherEffectAurora, 0.0f, 900.0f, 1, -2);
            if (g_scenery_weather_frames % 6u == 0) {
                if (static_cast<unsigned>(selector_random_roll(100)) <= 50)
                    emit_weather_effect(WeatherEffectSnow, RANDOM_FLOAT(1280),
                                        RANDOM_FLOAT(640) + 480.0, 1, 1);
                else
                    emit_weather_effect(WeatherEffectSnow, RANDOM_FLOAT(1280),
                                        RANDOM_FLOAT(640) + 480.0, -1, 1);
            }
            if (g_scenery_weather_frames % 90u == 0) {
                emit_weather_effect(WeatherEffectSnow + 1, RANDOM_FLOAT(1280),
                                    RANDOM_FLOAT(640) + 480.0, 1, 1);
            }
        } else {
            g_weather_scenery->target_background_red = 0.0f;
            g_weather_scenery->target_background_green = 0.0f;
            g_weather_scenery->target_background_blue = 0.0f;
        }
        break;
    case WEATHER_SUNSHOWER:
        if (stage_weather == StageWeatherAurora) {
            g_weather_scenery->target_background_red = -0.5f;
            g_weather_scenery->target_background_green = -0.5f;
            g_weather_scenery->target_background_blue = -0.0f;
            if (g_scenery_weather_frames == 0)
                emit_weather_effect(WeatherEffectAurora, 0.0f, 900.0f, 1, -2);
            if (g_scenery_weather_frames % 180u == 0)
                emit_weather_effect(WeatherEffectAurora + 1, RANDOM_FLOAT(640) + 320.0, 1980.0f, 1,
                                    1);
            if (g_scenery_weather_frames % 180u == 45)
                emit_weather_effect(WeatherEffectAurora + 2, RANDOM_FLOAT(640) + 320.0, 1980.0f, -1,
                                    1);
            if (g_scenery_weather_frames % 180u == 90)
                emit_weather_effect(WeatherEffectAurora + 3, RANDOM_FLOAT(640) + 320.0, 1980.0f, 1,
                                    1);
            if (g_scenery_weather_frames % 180u == 135)
                emit_weather_effect(WeatherEffectAurora + 4, RANDOM_FLOAT(640) + 320.0, 1980.0f, -1,
                                    1);
        } else if (stage_weather == StageWeatherOpen) {
            g_weather_scenery->target_background_red = 0.0f;
            g_weather_scenery->target_background_green = 0.0f;
            g_weather_scenery->target_background_blue = 0.0f;
            if (g_scenery_weather_frames == 0) {
                play_system_sound(SystemSoundSunshowerWeather);
                emit_weather_effect(WeatherEffectSunshower, 0.0f, 860.0f, 1, 1);
                emit_weather_effect(WeatherEffectSunshower + 5, 0.0f, 0.0f, 1, -1);
            }
            if (g_scenery_weather_frames % 240u == 0)
                emit_weather_effect(WeatherEffectSunshower + 1, RANDOM_FLOAT(1280), 900.0f, 1, 1);
            if (g_scenery_weather_frames % 240u == 60)
                emit_weather_effect(WeatherEffectSunshower + 2, RANDOM_FLOAT(1280), 900.0f, 1, 1);
            if (g_scenery_weather_frames % 240u == 120)
                emit_weather_effect(WeatherEffectSunshower + 3, RANDOM_FLOAT(1280), 900.0f, 1, 1);
            if (g_scenery_weather_frames % 240u == 180)
                emit_weather_effect(WeatherEffectSunshower + 4, RANDOM_FLOAT(1280), 900.0f, 1, 1);
        }
        break;
    case WEATHER_SPRINKLE:
        if (stage_weather == StageWeatherAurora) {
            g_weather_scenery->target_background_red = -0.5f;
            g_weather_scenery->target_background_green = -0.5f;
            g_weather_scenery->target_background_blue = -0.0f;
            if (g_scenery_weather_frames == 0)
                emit_weather_effect(WeatherEffectAurora, 0.0f, 900.0f, 1, -2);
            if (g_scenery_weather_frames % 180u == 0)
                emit_weather_effect(WeatherEffectAurora + 1, RANDOM_FLOAT(640) + 320.0, 1980.0f, 1,
                                    1);
            if (g_scenery_weather_frames % 180u == 45)
                emit_weather_effect(WeatherEffectAurora + 2, RANDOM_FLOAT(640) + 320.0, 1980.0f, -1,
                                    1);
            if (g_scenery_weather_frames % 180u == 90)
                emit_weather_effect(WeatherEffectAurora + 3, RANDOM_FLOAT(640) + 320.0, 1980.0f, 1,
                                    1);
            if (g_scenery_weather_frames % 180u == 135)
                emit_weather_effect(WeatherEffectAurora + 4, RANDOM_FLOAT(640) + 320.0, 1980.0f, -1,
                                    1);
        } else if (stage_weather == StageWeatherOpen) {
            if (g_scenery_weather_frames == 0)
                play_system_sound(SystemSoundRainWeather);
            g_weather_scenery->target_background_red = 0.0f;
            g_weather_scenery->target_background_green = 0.0f;
            g_weather_scenery->target_background_blue = 0.0f;
            if (g_scenery_weather_frames % 3u == 0) {
                if (static_cast<unsigned>(selector_random_roll(100)) <= 50)
                    emit_weather_effect(WeatherEffectSprinkle, RANDOM_FLOAT(1280),
                                        RANDOM_FLOAT(320) + 960.0, 1, 1);
                else
                    emit_weather_effect(WeatherEffectSprinkle, RANDOM_FLOAT(1280),
                                        RANDOM_FLOAT(320) + 960.0, -1, 1);
            }
        }
        break;
    case WEATHER_FIRST_HIT_BOOST:
        if (stage_weather == StageWeatherAurora) {
            g_weather_scenery->target_background_red = -0.5f;
            g_weather_scenery->target_background_green = -0.5f;
            g_weather_scenery->target_background_blue = -0.0f;
            if (g_scenery_weather_frames == 0)
                emit_weather_effect(WeatherEffectAurora, 0.0f, 900.0f, 1, -2);
            if (g_scenery_weather_frames % 180u == 0)
                emit_weather_effect(WeatherEffectAurora + 1, RANDOM_FLOAT(640) + 320.0, 1980.0f, 1,
                                    1);
            if (g_scenery_weather_frames % 180u == 45)
                emit_weather_effect(WeatherEffectAurora + 2, RANDOM_FLOAT(640) + 320.0, 1980.0f, -1,
                                    1);
            if (g_scenery_weather_frames % 180u == 90)
                emit_weather_effect(WeatherEffectAurora + 3, RANDOM_FLOAT(640) + 320.0, 1980.0f, 1,
                                    1);
            if (g_scenery_weather_frames % 180u == 135)
                emit_weather_effect(WeatherEffectAurora + 4, RANDOM_FLOAT(640) + 320.0, 1980.0f, -1,
                                    1);
        } else if (stage_weather == StageWeatherOpen) {
            g_weather_scenery->target_background_red = 0.0f;
            g_weather_scenery->target_background_green = 0.0f;
            g_weather_scenery->target_background_blue = -0.15f;
            if (g_scenery_weather_frames == 0) {
                play_system_sound(SystemSoundWindWeather);
                emit_weather_effect(WeatherEffectFirstHitBoost, 0.0f, -120.0f, 1, 1);
            }
        } else {
            g_weather_scenery->target_background_red = 0.0f;
            g_weather_scenery->target_background_green = 0.0f;
            g_weather_scenery->target_background_blue = 0.0f;
        }
        break;
    case WEATHER_WIND_AND_RAIN:
        if (stage_weather == StageWeatherAurora) {
            g_weather_scenery->target_background_red = -0.5f;
            g_weather_scenery->target_background_green = -0.5f;
            g_weather_scenery->target_background_blue = -0.0f;
            if (g_scenery_weather_frames == 0)
                emit_weather_effect(WeatherEffectAurora, 0.0f, 900.0f, 1, -2);
            if (g_scenery_weather_frames % 180u == 0)
                emit_weather_effect(WeatherEffectAurora + 1, RANDOM_FLOAT(640) + 320.0, 1980.0f, 1,
                                    1);
            if (g_scenery_weather_frames % 180u == 45)
                emit_weather_effect(WeatherEffectAurora + 2, RANDOM_FLOAT(640) + 320.0, 1980.0f, -1,
                                    1);
            if (g_scenery_weather_frames % 180u == 90)
                emit_weather_effect(WeatherEffectAurora + 3, RANDOM_FLOAT(640) + 320.0, 1980.0f, 1,
                                    1);
            if (g_scenery_weather_frames % 180u == 135)
                emit_weather_effect(WeatherEffectAurora + 4, RANDOM_FLOAT(640) + 320.0, 1980.0f, -1,
                                    1);
        } else if (stage_weather == StageWeatherOpen) {
            if (g_scenery_weather_frames == 0)
                play_system_sound(SystemSoundWindWeather);
            g_weather_scenery->target_background_red = -0.1f;
            g_weather_scenery->target_background_green = -0.1f;
            g_weather_scenery->target_background_blue = -0.1f;
            if (g_scenery_weather_frames % 20u == 0)
                emit_weather_effect(WeatherEffectWindAndRain, selector_random_roll(640) + 556u,
                                    2400.0f, 1, 1);
        } else {
            g_weather_scenery->target_background_red = 0.0f;
            g_weather_scenery->target_background_green = 0.0f;
            g_weather_scenery->target_background_blue = 0.0f;
        }
        break;
    case WEATHER_MOUNTAIN_VAPOR:
        if (stage_weather == StageWeatherAurora) {
            g_weather_scenery->target_background_red = -0.5f;
            g_weather_scenery->target_background_green = -0.5f;
            g_weather_scenery->target_background_blue = -0.0f;
            if (g_scenery_weather_frames == 0)
                emit_weather_effect(WeatherEffectAurora, 0.0f, 900.0f, 1, -2);
            if (g_scenery_weather_frames % 180u == 0)
                emit_weather_effect(WeatherEffectAurora + 1, RANDOM_FLOAT(640) + 320.0, 1980.0f, 1,
                                    1);
            if (g_scenery_weather_frames % 180u == 45)
                emit_weather_effect(WeatherEffectAurora + 2, RANDOM_FLOAT(640) + 320.0, 1980.0f, -1,
                                    1);
            if (g_scenery_weather_frames % 180u == 90)
                emit_weather_effect(WeatherEffectAurora + 3, RANDOM_FLOAT(640) + 320.0, 1980.0f, 1,
                                    1);
            if (g_scenery_weather_frames % 180u == 135)
                emit_weather_effect(WeatherEffectAurora + 4, RANDOM_FLOAT(640) + 320.0, 1980.0f, -1,
                                    1);
        } else if (stage_weather == StageWeatherOpen) {
            if (g_scenery_weather_frames == 0)
                play_system_sound(SystemSoundWindWeather);
            g_weather_scenery->target_background_red = 0.0f;
            g_weather_scenery->target_background_green = 0.0f;
            g_weather_scenery->target_background_blue = 0.0f;
            if (g_scenery_weather_frames % 15u == 0) {
                emit_weather_effect(WeatherEffectMountainVapor, -400.0 - RANDOM_FLOAT(128),
                                    selector_random_roll(640) - 180u, 1, 1);
            }
        } else {
            g_weather_scenery->target_background_red = 0.0f;
            g_weather_scenery->target_background_green = 0.0f;
            g_weather_scenery->target_background_blue = 0.0f;
        }
        break;
    case WEATHER_RIVER_MIST:
        if (stage_weather == StageWeatherAurora) {
            g_weather_scenery->target_background_red = -0.5f;
            g_weather_scenery->target_background_green = -0.5f;
            g_weather_scenery->target_background_blue = -0.0f;
            if (g_scenery_weather_frames == 0)
                emit_weather_effect(WeatherEffectAurora, 0.0f, 900.0f, 1, -2);
            if (g_scenery_weather_frames % 180u == 0)
                emit_weather_effect(WeatherEffectAurora + 1, RANDOM_FLOAT(640) + 320.0, 1980.0f, 1,
                                    1);
            if (g_scenery_weather_frames % 180u == 45)
                emit_weather_effect(WeatherEffectAurora + 2, RANDOM_FLOAT(640) + 320.0, 1980.0f, -1,
                                    1);
            if (g_scenery_weather_frames % 180u == 90)
                emit_weather_effect(WeatherEffectAurora + 3, RANDOM_FLOAT(640) + 320.0, 1980.0f, 1,
                                    1);
            if (g_scenery_weather_frames % 180u == 135)
                emit_weather_effect(WeatherEffectAurora + 4, RANDOM_FLOAT(640) + 320.0, 1980.0f, -1,
                                    1);
        } else if (stage_weather == StageWeatherOpen) {
            g_weather_scenery->target_background_red = -0.05f;
            g_weather_scenery->target_background_green = -0.05f;
            g_weather_scenery->target_background_blue = -0.05f;
            if (g_scenery_weather_frames == 0)
                emit_weather_effect(WeatherEffectRiverMist, 0.0f, -240.0f, 1, 1);
            if (g_scenery_weather_frames % 90u == 0) {
                if (static_cast<unsigned>(selector_random_roll(100)) <= 50)
                    emit_weather_effect(WeatherEffectRiverMist + 1, RANDOM_FLOAT(1600),
                                        -RANDOM_FLOAT(40), 1, 1);
                else
                    emit_weather_effect(WeatherEffectRiverMist + 1, RANDOM_FLOAT(1600),
                                        RANDOM_FLOAT(40), 1, -1);
            }
        } else {
            g_weather_scenery->target_background_red = 0.0f;
            g_weather_scenery->target_background_green = 0.0f;
            g_weather_scenery->target_background_blue = 0.0f;
        }
        break;
    case WEATHER_TYPHOON:
        if (stage_weather == StageWeatherAurora) {
            g_weather_scenery->target_background_red = -0.5f;
            g_weather_scenery->target_background_green = -0.5f;
            g_weather_scenery->target_background_blue = -0.0f;
            if (g_scenery_weather_frames == 0)
                emit_weather_effect(WeatherEffectAurora, 0.0f, 900.0f, 1, -2);
            if (g_scenery_weather_frames % 180u == 0)
                emit_weather_effect(WeatherEffectAurora + 1, RANDOM_FLOAT(640) + 320.0, 1980.0f, 1,
                                    1);
            if (g_scenery_weather_frames % 180u == 45)
                emit_weather_effect(WeatherEffectAurora + 2, RANDOM_FLOAT(640) + 320.0, 1980.0f, -1,
                                    1);
            if (g_scenery_weather_frames % 180u == 90)
                emit_weather_effect(WeatherEffectAurora + 3, RANDOM_FLOAT(640) + 320.0, 1980.0f, 1,
                                    1);
            if (g_scenery_weather_frames % 180u == 135)
                emit_weather_effect(WeatherEffectAurora + 4, RANDOM_FLOAT(640) + 320.0, 1980.0f, -1,
                                    1);
        } else if (stage_weather == StageWeatherOpen) {
            if (g_scenery_weather_frames == 0)
                play_system_sound(SystemSoundWindWeather);
            g_weather_scenery->target_background_red = -0.2f;
            g_weather_scenery->target_background_green = -0.2f;
            g_weather_scenery->target_background_blue = -0.2f;
            if (g_scenery_weather_frames % 20u == 0)
                emit_weather_effect(WeatherEffectTyphoon, selector_random_roll(640) + 556u, 2400.0f,
                                    1, 1);
        } else {
            g_weather_scenery->target_background_red = 0.0f;
            g_weather_scenery->target_background_green = 0.0f;
            g_weather_scenery->target_background_blue = 0.0f;
        }
        break;
    case WEATHER_RANDOM:
        if (stage_weather == StageWeatherOpen || stage_weather == StageWeatherAurora) {
            g_weather_scenery->target_background_red = -0.5f;
            g_weather_scenery->target_background_green = -0.5f;
            g_weather_scenery->target_background_blue = -0.0f;
            if (g_scenery_weather_frames == 0)
                emit_weather_effect(WeatherEffectAurora, 0.0f, 900.0f, 1, -2);
            if (g_scenery_weather_frames % 180u == 0)
                emit_weather_effect(WeatherEffectAurora + 1, RANDOM_FLOAT(640) + 320.0, 1980.0f, 1,
                                    1);
            if (g_scenery_weather_frames % 180u == 45)
                emit_weather_effect(WeatherEffectAurora + 2, RANDOM_FLOAT(640) + 320.0, 1980.0f, -1,
                                    1);
            if (g_scenery_weather_frames % 180u == 90)
                emit_weather_effect(WeatherEffectAurora + 3, RANDOM_FLOAT(640) + 320.0, 1980.0f, 1,
                                    1);
            if (g_scenery_weather_frames % 180u == 135)
                emit_weather_effect(WeatherEffectAurora + 4, RANDOM_FLOAT(640) + 320.0, 1980.0f, -1,
                                    1);
        } else {
            g_weather_scenery->target_background_red = 0.0f;
            g_weather_scenery->target_background_green = 0.0f;
            g_weather_scenery->target_background_blue = 0.0f;
        }
        break;
    case WEATHER_TENSHI_FINALE:
        g_weather_scenery->target_background_red = 0.0f;
        g_weather_scenery->target_background_green = 0.0f;
        g_weather_scenery->target_background_blue = 0.0f;
        break;
    }
}
}
