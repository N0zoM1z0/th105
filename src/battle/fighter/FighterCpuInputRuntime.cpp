#include "battle/BattleController.hpp"
#include "battle/SharedBattleRuntime.hpp"
#include "battle/collision/Collision.hpp"
#include <stddef.h>
namespace th105 {
typedef char cpu_x[offsetof(Character,position_x)==0xec?1:-1];
typedef char cpu_b4[offsetof(Character,input_horizontal)==0x6b4?1:-1];
typedef char cpu_b8[offsetof(Character,input_vertical)==0x6b8?1:-1];
void Character::update_cpu_input()
{
    switch (g_practice_settings->dummy_stance) {
    case 0: input_vertical = 0; break;
    case 1: input_vertical = 1; break;
    case 2: input_vertical = -1; break;
    }

    switch (g_practice_settings->dummy_movement) {
    case 0:
        input_horizontal = classify_fighter_x_boundary() > 0 ? 0 : -1;
        break;
    case 1:
        if (position_x < 630.0f)
            input_horizontal = 1;
        else if (position_x > 650.0f)
            input_horizontal = -1;
        else
            input_horizontal = 0;
        break;
    case 2:
        input_horizontal = classify_fighter_x_boundary() >= 0 ? 1 : 0;
        break;
    case 3:
    case 4:
        input_horizontal = 0;
        break;
    }
}
}
