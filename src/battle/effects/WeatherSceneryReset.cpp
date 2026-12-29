#include "battle/effects/WeatherScenery.hpp"
#include "battle/WeatherIds.hpp"
#include "EffectManager.hpp"
#include "battle/animation/EffectSprite.hpp"
#include "WeatherSceneryEmitter.hpp"
#include "ui/scene/Title.hpp"

#include <deque>
#include <map>
#include <vector>
#include "battle/BattleState.hpp"

namespace th105 {

void WeatherScenery::refresh_stage_sky(signed char stage_id)
{
    signed char sky_id = sky_ids_by_stage.find(stage_id)->second[sky_weather];
    if (sky_id != selected_sky_id) {
        selected_sky_id = sky_id;
        SkyLayer entry;
        entry.alpha = 0xff;
        if (sky_id >= 0)
            entry.sprite = &sprites[sky_id];
        else
            entry.sprite = 0;
        sky_layers.push_front(entry);
    }
}

void WeatherScenery::prepare_shutdown()
{
    sky_ids_by_stage.clear();
    for (unsigned i = 0; i < resources.size(); ++i)
        g_title_resource_manager.release_title_resource_handle(resources[i]);
    emitter.clear_effects_and_resources();
}

void WeatherScenery::reset_runtime_state()
{
    emitter.release_all_tracked_objects();
    selected_sky_id = -2;
    sky_weather = WEATHER_NONE;
    g_scenery_weather = WEATHER_NONE;
    g_scenery_weather_frames = 0;
    sky_layers.clear();
    refresh_stage_sky(g_battle_stage);
    target_background_red = 0.0f;
    target_background_green = 0.0f;
    target_background_blue = 0.0f;
}

} // namespace th105
