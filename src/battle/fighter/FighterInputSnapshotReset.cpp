#include "input/InputButtonIndex.hpp"
#include "battle/collision/Collision.hpp"
#include <stddef.h>
namespace th105 {
typedef char PreviousInputOffset[offsetof(Character, previous_input) == 0x6d4 ? 1 : -1];
typedef char snap_timer[offsetof(Character, buffered_press_frames) == 0x70c ? 1 : -1];
int Character::reset_input_snapshot()
{
    previous_input.horizontal = 0;
    previous_input.vertical = 0;
    previous_input.buttons[InputButtonA] = 0;
    previous_input.buttons[InputButtonB] = 0;
    previous_input.buttons[InputButtonC] = 0;
    previous_input.buttons[InputButtonD] = 0;
    previous_input.buttons[InputButtonAB] = 0;
    previous_input.buttons[InputButtonBC] = 0;
    buffered_press_frames = 0;
    return 0;
}
}
