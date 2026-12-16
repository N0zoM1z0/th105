#include "battle/BattleBaseEffectLifetime.hpp"

namespace th105 {

BattleBaseEffect g_battle_effect;
// D3DX effect data recovered from the original executable by the game build.
extern const unsigned char battle_effect_program[0xac8];

void __cdecl initialize_scene_auxiliary_6654a0()
{
    g_battle_effect.initialize(battle_effect_program, sizeof battle_effect_program);
}

void __cdecl shutdown_scene_auxiliary_6654c0()
{
    g_battle_effect.shutdown();
}

} // namespace th105
