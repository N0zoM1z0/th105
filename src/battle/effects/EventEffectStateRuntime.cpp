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

void EventEffectStateData::refresh_stage_sky(signed char stage_id)
{
    signed char sky_id =
        sky_ids_by_stage.find(stage_id)->second[current_event_id];
    if (sky_id != selected_sky_id) {
        selected_sky_id = sky_id;
        BackgroundRenderEntry entry;
        entry.alpha = 0xff;
        if (sky_id >= 0)
            entry.sprite = &sprites[static_cast<unsigned>(sky_id)];
        else
            entry.sprite = 0;
        sky_layers.push_front(entry);
    }
}

void EventEffectStateData::prepare_shutdown()
{
    sky_ids_by_stage.clear();
    for (unsigned i = 0; i < resources.size(); ++i)
        g_title_resource_manager.release_title_resource_handle(resources[i]);
    emitter.clear_effects_and_resources();
}

void EventEffectStateData::reset_runtime_state_469f40()
{
    emitter.release_all_tracked_objects();
    selected_sky_id = -2;
    current_event_id = WEATHER_NONE;
    g_event_runtime_state = WEATHER_NONE;
    g_event_runtime_zero = 0;
    sky_layers.clear();
    refresh_stage_sky(g_battle_stage);
    target_background_red = 0.0f;
    target_background_green = 0.0f;
    target_background_blue = 0.0f;
}

} // namespace th105
