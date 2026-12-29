#include "battle/BattleController.hpp"
#include "battle/SharedBattle.hpp"
#include "battle/collision/Collision.hpp"
#include <stddef.h>
namespace th105 {
typedef char cpu_x[offsetof(Character, position_x) == 0xec ? 1 : -1];
typedef char InputHorizontalOffset[offsetof(Character, input_horizontal) == 0x6b4 ? 1 : -1];
typedef char InputVerticalOffset[offsetof(Character, input_vertical) == 0x6b8 ? 1 : -1];
void Character::update_cpu_input()
{
    switch (g_practice_settings->dummy_stance) {
    case PracticeStanceStand:
        input_vertical = 0;
        break;
    case PracticeStanceCrouch:
        input_vertical = 1;
        break;
    case PracticeStanceJump:
        input_vertical = -1;
        break;
    }

    switch (g_practice_settings->dummy_movement) {
    case PracticeMoveLeft:
        input_horizontal = classify_fighter_x_boundary() > 0 ? 0 : -1;
        break;
    case PracticeMoveCenter:
        if (position_x < 630.0f)
            input_horizontal = 1;
        else if (position_x > 650.0f)
            input_horizontal = -1;
        else
            input_horizontal = 0;
        break;
    case PracticeMoveRight:
        input_horizontal = classify_fighter_x_boundary() >= 0 ? 1 : 0;
        break;
    case PracticeMoveStill:
    case 4: // Also stops; the menu exposes only values 0 through 3.
        input_horizontal = 0;
        break;
    }
}
}
