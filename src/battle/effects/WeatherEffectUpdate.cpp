#include "battle/effects/EffectIds.hpp"
#include "battle/effects/EffectObjectHierarchy.hpp"
#include "battle/WeatherIds.hpp"
#include "battle/BattleState.hpp"
#include "battle/collision/OutcomeRandom.hpp"
#include "engine/AngleLookup.hpp"

using namespace th105;

void WeatherEffectObject::update_action()
{
    short stage_weather = StageWeatherOpen;
    switch (static_cast<signed char>(g_battle_stage)) {
    case 4:
    case 6:
    case 14:
    case 16:
        stage_weather = StageWeatherSheltered;
        break;
    case 5:
        stage_weather = StageWeatherStage05;
        break;
    case 0:
        stage_weather = StageWeatherOpen;
        break;
    case 1:
        stage_weather = StageWeatherOpen;
        break;
    case 2:
        stage_weather = StageWeatherOpen;
        break;
    case 3:
        stage_weather = StageWeatherOpen;
        break;
    case 10:
        stage_weather = StageWeatherOpen;
        break;
    case 11:
        stage_weather = StageWeatherOpen;
        break;
    case 12:
        stage_weather = StageWeatherOpen;
        break;
    case 13:
        stage_weather = StageWeatherOpen;
        break;
    case 15:
        stage_weather = StageWeatherOpen;
        break;
    case 17:
        stage_weather = StageWeatherOpen;
        break;
    case 18:
        stage_weather = StageWeatherOpen;
        break;
    }
    switch (current_action) {
    case WeatherEffectSunny: {
        if (g_event_runtime_state != WEATHER_SUNNY || stage_weather)
            retiring = 1;
        if (retiring == 1) {
            if (color_alpha < 20) {
                --active;
                return;
            }
            color_alpha -= 20;
        } else
            color_alpha = lookup_orientation_sine(sequence_time) * 255.0;
        if (advance_frame_and_dispatch())
            --active;
        position_x = position_x - 1.0;
        if (sequence_time >= 180)
            --active;
        return;
    }
    case WeatherEffectSunny + 1: {
        if (g_event_runtime_state != WEATHER_SUNNY || stage_weather)
            retiring = 1;
        if (retiring == 1) {
            if (color_alpha < 20) {
                --active;
                return;
            }
            color_alpha -= 20;
        } else
            color_alpha = lookup_orientation_sine(sequence_time) * 255.0;
        if (advance_frame_and_dispatch())
            --active;
        position_x = position_x + 1.0;
        if (sequence_time >= 180)
            --active;
        return;
    }
    case WeatherEffectSunny + 2: {
        if (g_event_runtime_state != WEATHER_SUNNY || stage_weather)
            retiring = 1;
        if (retiring == 1) {
            if (color_alpha < 20) {
                --active;
                return;
            }
            color_alpha -= 20;
        } else
            color_alpha = lookup_orientation_sine(sequence_time) * 255.0;
        if (advance_frame_and_dispatch())
            --active;
        position_x = position_x - 1.0;
        if (sequence_time >= 180)
            --active;
        return;
    }
    case WeatherEffectSunny + 3: {
        if (g_event_runtime_state != WEATHER_SUNNY || stage_weather)
            retiring = 1;
        if (retiring == 1) {
            if (color_alpha >= 20)
                color_alpha -= 20;
            else {
                --active;
                return;
            }
        } else
            color_alpha = lookup_orientation_sine(sequence_time) * 255.0;
        position_x = position_x + 1.0;
        if (advance_frame_and_dispatch())
            --active;
        if (sequence_time >= 180)
            --active;
        return;
    }
    case WeatherEffectSunny + 4: {
        if (g_event_runtime_state != WEATHER_SUNNY || stage_weather)
            retiring = 1;
        if (retiring == 1) {
            if (color_alpha < 20) {
                --active;
                return;
            }
            color_alpha -= 20;
        } else if (color_alpha <= 235)
            color_alpha += 20;
        else
            color_alpha = 255;
        return;
    }
    case WeatherEffectDrizzle: {
        if (g_event_runtime_state != WEATHER_DRIZZLE || stage_weather)
            retiring = 1;
        if (retiring == 1) {
            if (color_alpha < 20) {
                --active;
                return;
            }
            color_alpha -= 20;
        }
        if (advance_frame_and_dispatch())
            --active;
        position_y = lookup_orientation_sine(-100) * 6.0 + position_y;
        const double cos_dir = lookup_orientation_cosine(-100);
        const double drift_x = cos_dir * 6.0;
        const double next_x = drift_x + position_x;
        position_x = next_x;
        if (sequence_time <= 60) {
            if (color_alpha < 250)
                color_alpha += 5;
            else
                color_alpha = 255;
        }
        if (sequence_time >= 180 || position_y < 480.0) {
            if (color_alpha <= 10)
                --active;
            else
                color_alpha -= 10;
        }
        return;
    }
    case WeatherEffectHail: {
        if (g_event_runtime_state != WEATHER_HAIL || stage_weather)
            retiring = 1;
        if (retiring == 1) {
            if (color_alpha < 20) {
                --active;
                return;
            }
            color_alpha -= 20;
        }
        if (frame_index == 0) {
            if (velocity_y + position_y <= -100.0) {
                frame_index = 1;
                frame_timer = 0;
                velocity_x = velocity_x * 0.5;
                velocity_y = -velocity_y * 0.15f;
                return;
            }
            if (position_y <= 0.0 && static_cast<unsigned>(selector_random_roll(100)) <= 30) {
                frame_index = 1;
                frame_timer = 0;
                velocity_x = velocity_x * 0.5;
                velocity_y = -velocity_y * 0.25;
                return;
            }
        }
        if (frame_index == 1) {
            velocity_y = velocity_y - 0.75;
            if (color_alpha < 10) {
                --active;
                return;
            }
            color_alpha -= 10;
        }
        position_y = velocity_y + position_y;
        position_x = velocity_x + position_x;
        if (advance_frame_and_dispatch())
            --active;
        return;
    }
    case WeatherEffectHail + 1: {
        if (g_event_runtime_state != WEATHER_HAIL || stage_weather)
            retiring = 1;
        if (retiring == 1) {
            if (color_alpha < 20) {
                --active;
                return;
            }
            color_alpha -= 20;
        }
        if (frame_index == 0) {
            if (velocity_y + position_y <= 0.0) {
                frame_index = 1;
                frame_timer = 0;
                velocity_x = velocity_x * 0.5;
                velocity_y = -velocity_y * 0.15f;
                return;
            }
            if (position_y < 50.0 && static_cast<unsigned>(selector_random_roll(100)) <= 30) {
                frame_index = 1;
                frame_timer = 0;
                velocity_x = velocity_x * 0.5;
                velocity_y = -velocity_y * 0.15f;
                return;
            }
        }
        if (frame_index == 1) {
            velocity_y = velocity_y - 0.5;
            if (color_alpha < 10) {
                --active;
                return;
            }
            color_alpha -= 10;
        }
        position_y = velocity_y + position_y;
        position_x = velocity_x + position_x;
        if (advance_frame_and_dispatch())
            --active;
        return;
    }
    case WeatherEffectHeavyFog: {
        if (g_event_runtime_state != WEATHER_HEAVY_FOG || stage_weather)
            retiring = 1;
        if (retiring == 1) {
            if (color_alpha < 10) {
                --active;
                return;
            }
            color_alpha -= 10;
        } else if (color_alpha <= 125)
            color_alpha += 3;
        else
            color_alpha = 128;
        drift = drift + 0.25;
        set_sprite_uv_size(drift, 0.0f);
        if (advance_frame_and_dispatch())
            --active;
        return;
    }
    case WeatherEffectHeavyFog + 1:
    case WeatherEffectHeavyFog + 2: {
        if (g_event_runtime_state != WEATHER_HEAVY_FOG || stage_weather)
            retiring = 1;
        if (retiring == 1 || sequence_time > 180) {
            if (color_alpha >= 3)
                color_alpha -= 3;
            else {
                --active;
                return;
            }
        } else if (color_alpha <= 125)
            color_alpha += 3;
        else
            color_alpha = 128;
        position_x = position_x - 0.6f;
        if (advance_frame_and_dispatch())
            --active;
        return;
    }
    case WeatherEffectSnow: {
        if (g_event_runtime_state != WEATHER_SNOW || stage_weather)
            retiring = 1;
        if (retiring == 1 || sequence_time > 240) {
            if (color_alpha >= 3)
                color_alpha -= 3;
            else {
                --active;
                return;
            }
        } else if (color_alpha <= 252)
            color_alpha += 3;
        else
            color_alpha = 255;
        if (position_y < -200.0) {
            --active;
            return;
        }
        velocity_x = lookup_orientation_sine(4 * sequence_time) * 0.02f + velocity_x;
        position_x = velocity_x * facing + position_x;
        position_y = velocity_y + position_y;
        if (advance_frame_and_dispatch())
            --active;
        return;
    }
    case WeatherEffectSnow + 1: {
        rotation_z = rotation_z + 1.0;
        if (g_event_runtime_state != WEATHER_SNOW || stage_weather)
            retiring = 1;
        if (retiring == 1 || sequence_time > 240) {
            if (color_alpha >= 3)
                color_alpha -= 3;
            else {
                --active;
                return;
            }
        } else if (color_alpha <= 252)
            color_alpha += 3;
        else
            color_alpha = 255;
        if (position_y < -200.0) {
            --active;
            return;
        }
        velocity_x = lookup_orientation_sine(4 * sequence_time) * 0.05f + velocity_x;
        position_x = velocity_x * facing + position_x;
        position_y = velocity_y + position_y;
        if (advance_frame_and_dispatch())
            --active;
        return;
    }
    case WeatherEffectSunshower: {
        if (g_event_runtime_state != WEATHER_SUNSHOWER || stage_weather)
            retiring = 1;
        if (retiring == 1) {
            if (color_alpha < 20) {
                --active;
                return;
            }
            color_alpha -= 20;
        } else if (color_alpha <= 252)
            color_alpha += 3;
        else
            color_alpha = 255;
        if (advance_frame_and_dispatch())
            --active;
        return;
    }
    case WeatherEffectSunshower + 1: {
        if (g_event_runtime_state != WEATHER_SUNSHOWER || stage_weather)
            retiring = 1;
        if (retiring == 1) {
            if (color_alpha < 20) {
                --active;
                return;
            }
            color_alpha -= 20;
        } else
            color_alpha = lookup_orientation_sine(sequence_time) * 255.0;
        if (advance_frame_and_dispatch())
            --active;
        position_x = position_x - 1.0;
        if (sequence_time >= 180)
            --active;
        return;
    }
    case WeatherEffectSunshower + 2: {
        if (g_event_runtime_state != WEATHER_SUNSHOWER || stage_weather)
            retiring = 1;
        if (retiring == 1) {
            if (color_alpha < 20) {
                --active;
                return;
            }
            color_alpha -= 20;
        } else
            color_alpha = lookup_orientation_sine(sequence_time) * 255.0;
        if (advance_frame_and_dispatch())
            --active;
        position_x = position_x + 1.0;
        if (sequence_time >= 180)
            --active;
        return;
    }
    case WeatherEffectSunshower + 3: {
        if (g_event_runtime_state != WEATHER_SUNSHOWER || stage_weather)
            retiring = 1;
        if (retiring == 1) {
            if (color_alpha < 20) {
                --active;
                return;
            }
            color_alpha -= 20;
        } else
            color_alpha = lookup_orientation_sine(sequence_time) * 255.0;
        if (advance_frame_and_dispatch())
            --active;
        position_x = position_x - 1.0;
        if (sequence_time >= 180)
            --active;
        return;
    }
    case WeatherEffectSunshower + 4: {
        if (g_event_runtime_state != WEATHER_SUNSHOWER || stage_weather)
            retiring = 1;
        if (retiring == 1) {
            if (color_alpha >= 20)
                color_alpha -= 20;
            else {
                --active;
                return;
            }
        } else
            color_alpha = lookup_orientation_sine(sequence_time) * 255.0;
        position_x = position_x + 1.0;
        if (advance_frame_and_dispatch())
            --active;
        if (sequence_time >= 180)
            --active;
        return;
    }
    case WeatherEffectSunshower + 5: {
        if (g_event_runtime_state != WEATHER_SUNSHOWER || stage_weather)
            retiring = 1;
        if (retiring == 1) {
            if (color_alpha < 20) {
                --active;
                return;
            }
            color_alpha -= 20;
        } else if (color_alpha <= 235)
            color_alpha += 20;
        else
            color_alpha = 255;
        return;
    }
    case WeatherEffectSprinkle: {
        if (g_event_runtime_state != WEATHER_SPRINKLE || stage_weather)
            retiring = 1;
        if (retiring == 1) {
            if (color_alpha < 20) {
                --active;
                return;
            }
            color_alpha -= 20;
        }
        if (advance_frame_and_dispatch())
            --active;
        position_y = lookup_orientation_sine_quantized_abs(-rotation_z) * 60.0 + position_y;
        position_x =
            lookup_orientation_cosine_quantized_abs(-rotation_z) * 60.0 * facing + position_x;
        if (sequence_time <= 20) {
            if (color_alpha < 240)
                color_alpha += 15;
            else
                color_alpha = 255;
        }
        if (sequence_time >= 180 || position_y < 480.0) {
            if (color_alpha <= 25)
                --active;
            else
                color_alpha -= 25;
        }
        return;
    }
    case WeatherEffectFirstHitBoost: {
        if (g_event_runtime_state != WEATHER_FIRST_HIT_BOOST || stage_weather)
            retiring = 1;
        if (retiring == 1) {
            if (color_alpha < 20) {
                --active;
                return;
            }
            color_alpha -= 20;
        } else if (color_alpha <= 125)
            color_alpha += 3;
        else
            color_alpha = 128;
        drift = drift + 0.25;
        set_sprite_uv_size(drift, 0.0f);
        return;
    }
    case WeatherEffectWindAndRain: {
        if (g_event_runtime_state != WEATHER_WIND_AND_RAIN || stage_weather)
            retiring = 1;
        if (retiring == 1) {
            if (color_alpha < 20) {
                --active;
                return;
            }
            color_alpha -= 20;
        }
        if (advance_frame_and_dispatch())
            --active;
        position_y = lookup_orientation_sine_quantized_abs(-rotation_z - 90.0) * 40.0 + position_y;
        position_x =
            lookup_orientation_cosine_quantized_abs(-rotation_z - 90.0) * 40.0 + position_x;
        if (sequence_time <= 20) {
            if (color_alpha < 240)
                color_alpha += 15;
            else
                color_alpha = 255;
        }
        if (sequence_time >= 180 || position_y < 480.0) {
            if (color_alpha <= 25)
                --active;
            else
                color_alpha -= 25;
        }
        return;
    }
    case WeatherEffectMountainVapor: {
        set_velocity_polar(-10.0f, 100.0f);
        if (position_x > 1880.0) {
            --active;
            return;
        }
        position_x = velocity_x + position_x;
        position_y = velocity_y + position_y;
        return;
    }
    case WeatherEffectRiverMist: {
        if (g_event_runtime_state != WEATHER_RIVER_MIST || stage_weather)
            retiring = 1;
        if (retiring == 1) {
            if (color_alpha < 20) {
                --active;
                return;
            }
            color_alpha -= 20;
        } else if (color_alpha <= 125)
            color_alpha += 3;
        else
            color_alpha = 128;
        drift = drift - 0.5;
        set_sprite_uv_size(drift, 0.0f);
        return;
    }
    case WeatherEffectRiverMist + 1: {
        if (g_event_runtime_state != WEATHER_RIVER_MIST || stage_weather)
            retiring = 1;
        if (retiring == 1 || sequence_time > 180) {
            if (color_alpha >= 3)
                color_alpha -= 3;
            else {
                --active;
                return;
            }
        } else if (color_alpha <= 252)
            color_alpha += 3;
        else
            color_alpha = 255;
        position_x = position_x - 0.8f;
        if (advance_frame_and_dispatch())
            --active;
        return;
    }
    case WeatherEffectTyphoon: {
        if (g_event_runtime_state != WEATHER_TYPHOON || stage_weather)
            retiring = 1;
        if (retiring == 1) {
            if (color_alpha < 20) {
                --active;
                return;
            }
            color_alpha -= 20;
        }
        if (advance_frame_and_dispatch())
            --active;
        position_y = lookup_orientation_sine_quantized_abs(-rotation_z - 90.0) * 60.0 + position_y;
        position_x =
            lookup_orientation_cosine_quantized_abs(-rotation_z - 90.0) * 60.0 + position_x;
        if (sequence_time <= 20) {
            if (color_alpha < 240)
                color_alpha += 15;
            else
                color_alpha = 255;
        }
        if (sequence_time >= 180 || position_y < 480.0) {
            if (color_alpha <= 25)
                --active;
            else
                color_alpha -= 25;
        }
        return;
    }
    case WeatherEffectStage05: {
        if (spawn_weather != g_event_runtime_state ||
            (g_event_runtime_state != WEATHER_RANDOM && g_battle_stage != 5) ||
            (g_event_runtime_state == WEATHER_NONE && g_battle_stage == 5) ||
            g_event_runtime_state == WEATHER_TENSHI_FINALE)
            retiring = 1;
        if (retiring == 1) {
            if (color_alpha < 20) {
                --active;
                return;
            }
            color_alpha -= 20;
        } else if (color_alpha <= 252)
            color_alpha += 3;
        else
            color_alpha = 255;
        if (advance_frame_and_dispatch())
            --active;
        return;
    }
    case WeatherEffectStage05 + 1: {
        if ((g_event_runtime_state != WEATHER_RANDOM && g_battle_stage != 5) ||
            (g_event_runtime_state == WEATHER_NONE && g_battle_stage == 5) ||
            g_event_runtime_state == WEATHER_TENSHI_FINALE)
            retiring = 1;
        if (retiring == 1) {
            if (color_alpha < 20) {
                --active;
                return;
            }
            color_alpha -= 20;
        } else
            color_alpha = lookup_orientation_sine(sequence_time) * 255.0;
        if (advance_frame_and_dispatch())
            --active;
        rotation_z = drift + rotation_z;
        scale_y = scale_y + 0.01f;
        if (sequence_time >= 180)
            --active;
        return;
    }
    case WeatherEffectStage05 + 2: {
        if ((g_event_runtime_state != WEATHER_RANDOM && g_battle_stage != 5) ||
            (g_event_runtime_state == WEATHER_NONE && g_battle_stage == 5) ||
            g_event_runtime_state == WEATHER_TENSHI_FINALE)
            retiring = 1;
        if (retiring == 1) {
            if (color_alpha < 20) {
                --active;
                return;
            }
            color_alpha -= 20;
        } else
            color_alpha = lookup_orientation_sine(sequence_time) * 255.0;
        if (advance_frame_and_dispatch())
            --active;
        rotation_z = drift + rotation_z;
        scale_y = scale_y + 0.01f;
        if (sequence_time >= 180)
            --active;
        return;
    }
    case WeatherEffectStage05 + 3: {
        if ((g_event_runtime_state != WEATHER_RANDOM && g_battle_stage != 5) ||
            (g_event_runtime_state == WEATHER_NONE && g_battle_stage == 5) ||
            g_event_runtime_state == WEATHER_TENSHI_FINALE)
            retiring = 1;
        if (retiring == 1) {
            if (color_alpha < 20) {
                --active;
                return;
            }
            color_alpha -= 20;
        } else
            color_alpha = lookup_orientation_sine(sequence_time) * 255.0;
        if (advance_frame_and_dispatch())
            --active;
        rotation_z = drift + rotation_z;
        scale_y = scale_y + 0.01f;
        if (sequence_time >= 180)
            --active;
        return;
    }
    case WeatherEffectStage05 + 4: {
        if ((g_event_runtime_state != WEATHER_RANDOM && g_battle_stage != 5) ||
            (g_event_runtime_state == WEATHER_NONE && g_battle_stage == 5) ||
            g_event_runtime_state == WEATHER_TENSHI_FINALE)
            retiring = 1;
        if (retiring == 1) {
            if (color_alpha >= 20)
                color_alpha -= 20;
            else {
                --active;
                return;
            }
        } else
            color_alpha = lookup_orientation_sine(sequence_time) * 255.0;
        rotation_z = drift + rotation_z;
        scale_y = scale_y + 0.01f;
        if (advance_frame_and_dispatch())
            --active;
        if (sequence_time >= 180)
            --active;
        return;
    }
    case 170: {
        if (color_alpha >= 3)
            color_alpha -= 3;
        else {
            --active;
            return;
        }
        if (advance_frame_and_dispatch())
            --active;
        return;
    }
    }
}
