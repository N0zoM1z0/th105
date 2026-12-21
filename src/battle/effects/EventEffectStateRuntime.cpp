#include "battle/effects/EventEffectStateData.hpp"
#include "battle/WeatherIds.hpp"
#include "EffectManager.hpp"
#include "battle/animation/EffectSprite.hpp"
#include "EventEffectState.hpp"
#include "ui/scene/Title.hpp"

#include <deque>
#include <map>
#include <vector>

namespace th105 {

extern int g_event_runtime_state;
extern int g_event_runtime_zero;

void EventEffectStateData::publish_stage_state(signed char state)
{
    signed char next =
        stage_rows.find(state)->second[current_event_id];
    if (next != current_stage) {
        current_stage = next;
        BackgroundRenderEntry entry;
        entry.alpha = 0xff;
        if (next >= 0)
            entry.sprite = &sprites[static_cast<unsigned>(next)];
        else
            entry.sprite = 0;
        background_entries.push_back(entry);
    }
}

void EventEffectStateData::prepare_shutdown()
{
    stage_rows.clear();
    for (unsigned i = 0; i < resources.size(); ++i)
        g_title_resource_manager.release_title_resource_handle(resources[i]);
    emitter.clear_effects_and_resources();
}

void EventEffectStateData::reset_runtime_state_469f40()
{
    emitter.release_all_tracked_objects();
    current_stage = -2;
    current_event_id = WEATHER_NONE;
    g_event_runtime_state = WEATHER_NONE;
    g_event_runtime_zero = 0;
    background_entries.clear();
    publish_stage_state(g_battle_stage);
    target_background_red = 0.0f;
    target_background_green = 0.0f;
    target_background_blue = 0.0f;
}

} // namespace th105
