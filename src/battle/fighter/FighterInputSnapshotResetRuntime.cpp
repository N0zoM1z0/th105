#include "battle/collision/Collision.hpp"
#include <stddef.h>
namespace th105 {
typedef char PreviousInputOffset[offsetof(Character,previous_input)==0x6d4?1:-1];
typedef char snap_timer[offsetof(Character,buffered_press_frames)==0x70c?1:-1];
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
    buffered_press_frames = 0;
    return 0;
}
}
