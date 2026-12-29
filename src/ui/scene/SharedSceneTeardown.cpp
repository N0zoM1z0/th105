#define WIN32_LEAN_AND_MEAN
#include "battle/BattleObjectManager.hpp"
#include "battle/effects/WeatherScenery.hpp"
#include "battle/fighter/FighterRoster.hpp"
#include "battle/SharedBattle.hpp"

#include <new>
#include "ui/scene/SceneManagerBootstrap.hpp"
#include "ui/scene/SharedSceneTeardown.hpp"

namespace th105 {

void __cdecl destroy_shared_battle_runtime()
{
    destroy_scene_managers();
    g_weather_scenery->prepare_shutdown();
    g_battle_effect_pool->clear_effects_and_resources();
    operator delete(g_practice_settings);
    delete g_battle_effect_pool;
    delete g_weather_scenery;
    delete g_battle_object_manager;
    delete g_fighter_roster;
}

} // namespace th105
