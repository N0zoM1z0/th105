#include "battle/effects/EffectIds.hpp"
#include "battle/effects/EffectObjectHierarchy.hpp"

using namespace th105;

namespace th105 {
int __cdecl selector_random_roll(int);
float __cdecl lookup_orientation_cosine_quantized_abs(float);
float __cdecl lookup_orientation_sine_quantized_abs(float);
extern int g_event_runtime_state;

#define RANDOM_FLOAT(n) static_cast<float>(static_cast<unsigned>(selector_random_roll(n)))
} // namespace th105

void WeatherEffectObject::initialize_effect_action()
{
    drift = 0.0f;
    unread_action_value = 0.0f;
    retiring = 0;
    spawn_weather = 0;
    switch (current_action) {
    case WeatherEffectSunny:
    case WeatherEffectSunny + 1:
    case WeatherEffectSunny + 2:
    case WeatherEffectSunny + 3:
    case WeatherEffectDrizzle:
    case WeatherEffectSunshower + 1: case WeatherEffectSunshower + 2: case WeatherEffectSunshower + 3: case WeatherEffectSunshower + 4:
        color_alpha = 0; rotation_z = 10.0f; break;
    case WeatherEffectHail:
        rotation_z = static_cast<float>(80.0 - RANDOM_FLOAT(25));
        velocity_x = static_cast<float>(lookup_orientation_cosine_quantized_abs(rotation_z) * 60.0);
        velocity_y = static_cast<float>(lookup_orientation_sine_quantized_abs(rotation_z) * -60.0);
        break;
    case WeatherEffectHail + 1:
        rotation_z = static_cast<float>(80.0 - RANDOM_FLOAT(25));
        velocity_x = static_cast<float>(lookup_orientation_cosine_quantized_abs(rotation_z) * 50.0);
        velocity_y = static_cast<float>(lookup_orientation_sine_quantized_abs(rotation_z) * -50.0);
        break;
    case WeatherEffectHeavyFog:
        color_alpha = 0; retiring = 0;
        if (position_y >= 480.0) rotation_z = 180.0f;
        break;
    case WeatherEffectHeavyFog + 1: case WeatherEffectHeavyFog + 2:
        color_alpha = 0;
        scale_x = static_cast<float>(RANDOM_FLOAT(100) * 0.01f + 1.0);
        scale_y = static_cast<float>(RANDOM_FLOAT(100) * 0.01f + 1.0);
        retiring = 0; break;
    case WeatherEffectSnow:
        color_alpha = 0; retiring = 0;
        velocity_x = static_cast<float>(static_cast<float>(RANDOM_FLOAT(40) * 0.1f) - 2.0);
        velocity_y = static_cast<float>(-2.0 - static_cast<float>(RANDOM_FLOAT(150) * 0.01f));
        scale_x = static_cast<float>(RANDOM_FLOAT(75) * 0.01f + 0.25);
        scale_y = scale_x; break;
    case WeatherEffectSnow + 1:
        color_alpha = 0; retiring = 0;
        velocity_x = static_cast<float>(static_cast<float>(RANDOM_FLOAT(40) * 0.1f) - 2.0);
        velocity_y = static_cast<float>(-3.0 - static_cast<float>(RANDOM_FLOAT(200) * 0.01f));
        scale_x = static_cast<float>(RANDOM_FLOAT(100) * 0.01f + 0.5);
        scale_y = scale_x; break;
    case WeatherEffectSunshower: case WeatherEffectRiverMist:
        color_alpha = 0; retiring = 0; break;
    case WeatherEffectSunshower + 5: retiring = 0; break;
    case WeatherEffectSprinkle:
        retiring = 0;
        rotation_z = static_cast<float>(95.0 - RANDOM_FLOAT(10));
        color_alpha = 0;
        scale_x = static_cast<float>(RANDOM_FLOAT(100) * 0.01f + 1.0);
        scale_y = scale_x; break;
    case WeatherEffectFirstHitBoost:
        scale_x = 1.5f; color_alpha = 0; retiring = 0; break;
    case WeatherEffectWindAndRain:
        rotation_z = static_cast<float>(RANDOM_FLOAT(15) + 30.0);
        color_alpha = 0; break;
    case WeatherEffectMountainVapor:
        scale_x = static_cast<float>(RANDOM_FLOAT(100) * 0.01f + 1.0);
        scale_y = scale_x; rotation_z = -10.0f; break;
    case WeatherEffectRiverMist + 1: case 133:
        color_alpha = 0;
        scale_x = static_cast<float>(RANDOM_FLOAT(100) * 0.01f + 1.0);
        scale_y = static_cast<float>(RANDOM_FLOAT(100) * 0.01f + 1.0);
        retiring = 0; break;
    case WeatherEffectTyphoon:
        rotation_z = static_cast<float>(RANDOM_FLOAT(15) + 30.0);
        color_alpha = 0; break;
    case WeatherEffectStage05:
        color_alpha = 0; scale_y = 2.0f;
        spawn_weather = g_event_runtime_state; break;
    case WeatherEffectStage05 + 1: case WeatherEffectStage05 + 2: case WeatherEffectStage05 + 3: case WeatherEffectStage05 + 4:
        rotation_z = static_cast<float>(RANDOM_FLOAT(50) - 25.0);
        color_alpha = 0;
        drift = static_cast<float>(RANDOM_FLOAT(10) * 0.01f); break;
    case 170: scale_x = 3.0f; scale_y = 1.5f; break;
    }
}

namespace th105 {
}
