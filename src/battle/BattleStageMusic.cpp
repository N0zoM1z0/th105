#include "battle/effects/BattleEnvironment.hpp"

#include "battle/BattleObjectManagerRuntime.hpp"
#include "battle/effects/EventEffectState.hpp"
#include "battle/effects/EventEffectStateData.hpp"

extern "C" const char arcade_bgm_path_format[] = "data/bgm/st%02d.ogg";

void Environment::set_stage_music(int stage, int fade_ticks)
{
    th105::g_battle_object_manager->publish_stage(stage, fade_ticks, true);
    th105::g_event_effect_state
        ->publish_stage_state(static_cast<signed char>(stage));
}
