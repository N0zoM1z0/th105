#include "battle/info/InfoManager.hpp"
#include "battle/BattleManagerBase.hpp"
#include "battle/effects/EffectObjectHierarchy.hpp"
#include "battle/effects/EventEffectState.hpp"
#include "battle/effects/EventEffectStateData.hpp"
#include "battle/effects/EffectGlobalCalls.hpp"
namespace th105 {
WeatherEffectObject *__cdecl emit_weather_effect(int id, float x, float y, int facing, int flag)
{
    return g_event_effect_state->emit_effect(id, x, y, facing, flag);
}
}

InfoEffectObject *InfoEffectObject::emit_info_effect(int id, float x, float y, int facing, int flag)
{
    return th105::g_info_manager->emit_effect(id, x, y, facing, flag);
}

void InfoEffectObject::set_round_start_request(int value)
{
    th105::g_scene_renderer->round_start_request = value;
}
