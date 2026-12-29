#pragma once

#include "battle/effects/EffectManager.hpp"
#include "battle/animation/EffectSprite.hpp"
#include "battle/effects/WeatherSceneryEmitter.hpp"
#include <deque>
#include <map>
#include <vector>

namespace th105 {
// The resource-owning event/effect state. Construction leaves the background
// RGB targets untouched; the runtime reset initializes them after loading.
struct WeatherScenery {
    int sky_weather;
    signed char selected_sky_id; // Negative means no sky sprite.
    std::vector<unsigned> resources;
    std::vector<CEffectSprite> sprites;
    // The newest sky is first. Older layers fade above it.
    std::deque<SkyLayer> sky_layers;
    std::map<signed char, std::vector<unsigned char> > sky_ids_by_stage;
    CEffectManager<WeatherEffectObject> emitter;
    float target_background_red;
    float target_background_green;
    float target_background_blue;

    WeatherScenery();
    ~WeatherScenery();
    WeatherEffectObject *emit_effect(int effect_id, float x, float y, int facing, int layer);
    void render_background_effects();
    void update_sky_layers();
    void render_emitter_layer(signed char layer);
    void set_sky_weather(int weather_id);
    void load_scenery();
    void refresh_stage_sky(signed char stage_id);
    void prepare_shutdown();
    void reset_runtime_state();
};
}
