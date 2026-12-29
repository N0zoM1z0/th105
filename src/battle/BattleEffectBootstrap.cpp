#include "battle/CBaseEffectLifetime.hpp"
#include "battle/BattleEffectBootstrap.hpp"

namespace th105 {

CBaseEffect g_battle_effect;
// D3DX effect data, extracted from the original executable by the game build.

void __cdecl initialize_scene_auxiliary()
{
    g_battle_effect.initialize(battle_effect_program, sizeof battle_effect_program);
}

void __cdecl shutdown_scene_auxiliary()
{
    g_battle_effect.shutdown();
}

} // namespace th105
