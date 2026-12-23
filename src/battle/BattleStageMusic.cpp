#include "battle/effects/BattleEnvironment.hpp"

#include "battle/BattleObjectManagerRuntime.hpp"
#include "battle/effects/EventEffectState.hpp"
#include "battle/effects/EventEffectStateData.hpp"
#include "battle/BattleStageMusic.hpp"

extern "C" const char arcade_bgm_path_format[] = "data/bgm/st%02d.ogg";

void Environment::change_stage(int stage_id, int fade_ticks)
{
    th105::g_battle_object_manager->publish_stage(stage_id, fade_ticks, true);
    th105::g_event_effect_state
        ->refresh_stage_sky(stage_id);
}
