#pragma once

#include "battle/effects/EffectManager.hpp"
#include "battle/animation/EffectSprite.hpp"
#include "battle/effects/EventEffectState.hpp"
#include <deque>
#include <map>
#include <vector>

namespace th105 {
// The resource-owning event/effect state. Construction leaves the background
// RGB targets untouched; the runtime reset initializes them after loading.
struct EventEffectStateData {
    int current_event_id;
    signed char selected_sky_id; // Negative means no sky sprite.
    unsigned char reserved_05[3];
    std::vector<unsigned> resources;
    std::vector<CEffectSprite> sprites;
    // The newest sky is first. Older layers fade above it.
    std::deque<BackgroundRenderEntry> sky_layers;
    std::map<signed char, std::vector<unsigned char> > sky_ids_by_stage;
    CEffectManager<WeatherEffectObject> emitter;
    float target_background_red;
    float target_background_green;
    float target_background_blue;

    EventEffectStateData();
    ~EventEffectStateData();
    WeatherEffectObject *emit_effect(int effect_id, float x, float y, int flag_a, int flag_b);
    void render_background_effects();
    void update_background_entries();
    void dispatch_emitter_state(signed char layer);
    void set_event_id(int event_id);
    void initialize_effect_runtime();
    void refresh_stage_sky(signed char stage_id);
    void prepare_shutdown();
    void reset_runtime_state_469f40();
};
}
