#define WIN32_LEAN_AND_MEAN
#include "battle/BattleObjectManagerRuntime.hpp"
#include "battle/effects/EventEffectStateData.hpp"
#include "battle/fighter/FighterPhaseContext.hpp"
#include "battle/SharedBattleRuntime.hpp"

#include <new>
#include "ui/scene/SceneManagerBootstrap.hpp"
#include "ui/scene/SharedSceneTeardown.hpp"

namespace th105 {

void __cdecl destroy_shared_battle_runtime()
{
    destroy_scene_managers();
    g_event_effect_state->prepare_shutdown();
    g_battle_effect_pool->clear_effects_and_resources();
    operator delete(g_practice_settings);
    delete g_battle_effect_pool;
    delete g_event_effect_state;
    delete g_battle_object_manager;
    delete g_fighter_phase_context;
}

} // namespace th105
