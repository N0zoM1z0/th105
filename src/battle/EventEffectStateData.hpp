#pragma once

#include "battle/EffectManager.hpp"
#include "battle/EffectSprite.hpp"
#include "battle/EventEffectState.hpp"
#include <deque>
#include <map>
#include <vector>

namespace th105 {
// The resource-owning event/effect state. Construction leaves the coordinates
// untouched; the runtime reset initializes them after loading resources.
struct EventEffectStateData {
    int current_event_id;
    signed char current_stage;
    unsigned char reserved_05[3];
    std::vector<unsigned> resources_08;
    std::vector<CEffectSprite> sprites;
    std::deque<BackgroundRenderEntry> background_entries;
    std::map<signed char, std::vector<unsigned char> > stage_rows;
    CEffectManager<WeatherEffectObject> emitter;
    float runtime_x;
    float runtime_y;
    float runtime_z;

    EventEffectStateData();
    ~EventEffectStateData();
    WeatherEffectObject *emit_effect(int effect_id, float x, float y, int flag_a, int flag_b);
    void render_background_effects();
    void update_background_entries_469b70();
    void dispatch_emitter_state(signed char layer);
    void set_event_id(int event_id);
    void initialize_effect_runtime();
    void publish_stage_state_469d50(signed char state);
    void prepare_shutdown_469ec0();
    void reset_runtime_state_469f40();
};
}
