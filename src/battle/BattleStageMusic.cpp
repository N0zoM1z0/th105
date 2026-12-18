#include "BattleStageMusic.hpp"

#include "battle/BattleObjectManagerRuntime.hpp"
#include "battle/effects/EventEffectState.hpp"
#include "battle/effects/EventEffectStateData.hpp"

extern "C" const char arcade_bgm_path_format[] = "data/bgm/st%02d.ogg";

namespace th105 {

void BattleAudioSetupView::set_stage_music_433860(int stage, int value)
{
    g_battle_object_manager->publish_stage(stage, value, true);
    g_event_effect_state
        ->publish_stage_state(static_cast<signed char>(stage));
}

} // namespace th105
