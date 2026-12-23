#include "battle/effects/BattleEnvironment.hpp"

#include "battle/BattleObjectManager.hpp"
#include "battle/effects/WeatherSceneryEmitter.hpp"
#include "battle/effects/WeatherScenery.hpp"
#include "battle/BattleStageMusic.hpp"

extern "C" const char arcade_bgm_path_format[] = "data/bgm/st%02d.ogg";

void Environment::change_stage(int stage_id, int fade_ticks)
{
    th105::g_battle_object_manager->set_stage(stage_id, fade_ticks, true);
    th105::g_weather_scenery->refresh_stage_sky(stage_id);
}
