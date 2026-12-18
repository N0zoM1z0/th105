#include "battle/collision/Collision.hpp"
#include <stddef.h>
namespace th105 {
typedef char snap_d4[offsetof(Character,previous_input)==0x6d4?1:-1];
typedef char snap_timer[offsetof(Character,snapshot_timer_70c)==0x70c?1:-1];
int Character::reset_input_snapshot()
{
    previous_input.horizontal = 0;
    previous_input.vertical = 0;
    previous_input.buttons[0] = 0;
    previous_input.buttons[1] = 0;
    previous_input.buttons[2] = 0;
    previous_input.buttons[3] = 0;
    previous_input.buttons[4] = 0;
    previous_input.buttons[5] = 0;
    snapshot_timer_70c = 0;
    return 0;
}
}
