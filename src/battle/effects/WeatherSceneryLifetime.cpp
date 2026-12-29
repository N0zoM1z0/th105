#include "battle/effects/WeatherScenery.hpp"
#include "battle/effects/EffectManager.hpp"
#include "battle/animation/EffectSprite.hpp"
#include "battle/effects/WeatherSceneryEmitter.hpp"

#include <deque>
#include <map>
#include <stddef.h>
#include <vector>

namespace th105 {

typedef char WeatherScenery_resources_off[(offsetof(WeatherScenery, resources) == 0x08) ? 1 : -1];
typedef char WeatherScenery_sprites_off[(offsetof(WeatherScenery, sprites) == 0x18) ? 1 : -1];
typedef char WeatherScenery_background_off[(offsetof(WeatherScenery, sky_layers) == 0x28) ? 1 : -1];
typedef char WeatherScenery_rows_off[(offsetof(WeatherScenery, sky_ids_by_stage) == 0x3c) ? 1 : -1];
typedef char WeatherScenery_emitter_off[(offsetof(WeatherScenery, emitter) == 0x48) ? 1 : -1];
typedef char
    WeatherScenery_x_off[(offsetof(WeatherScenery, target_background_red) == 0xdc) ? 1 : -1];
typedef char
    WeatherScenery_z_off[(offsetof(WeatherScenery, target_background_blue) == 0xe4) ? 1 : -1];
typedef char WeatherScenery_size[(sizeof(WeatherScenery) == 0xe8) ? 1 : -1];

WeatherScenery::WeatherScenery()
{
    g_weather_scenery = this;
}

WeatherScenery::~WeatherScenery()
{
}

} // namespace th105
