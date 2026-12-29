#include "battle/info/InfoManager.hpp"
#include "battle/BattleManagerBase.hpp"
#include "battle/effects/EffectObjectHierarchy.hpp"
#include "battle/effects/WeatherSceneryEmitter.hpp"
#include "battle/effects/WeatherScenery.hpp"
#include "battle/effects/EffectGlobalCalls.hpp"
namespace th105 {
WeatherEffectObject *__cdecl emit_weather_effect(int id, float x, float y, int facing, int flag)
{
    return g_weather_scenery->emit_effect(id, x, y, facing, flag);
}
}

InfoEffectObject *InfoEffectObject::emit_info_effect(int effect_id, float x, float y, int facing,
                                                     int layer)
{
    return th105::g_info_manager->emit_effect(effect_id, x, y, facing, layer);
}

void InfoEffectObject::set_round_start_request(int value)
{
    th105::g_scene_renderer->round_start_request = value;
}
