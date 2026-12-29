#include "input/InputButtonIndex.hpp"
#include "battle/collision/Collision.hpp"
#include "battle/fighter/FighterResets.hpp"

namespace th105 {

void __fastcall clear_fighter_attack_input(CBattleManagerBase *context)
{
    Character *volatile *fighter = context->fighters;
    int count = 2;
    do {
        (*fighter)->previous_input.buttons[InputButtonA] = 0;
        (*fighter)->released_a = 0;
        (*fighter)->input_a = 0;
        (*fighter)->previous_input.buttons[InputButtonB] = 0;
        (*fighter)->released_b = 0;
        (*fighter)->input_b = 0;
        (*fighter)->previous_input.buttons[InputButtonC] = 0;
        (*fighter)->released_c = 0;
        (*fighter)->input_c = 0;
        (*fighter)->previous_input.buttons[InputButtonBC] = 0;
        (*fighter)->released_bc = 0;
        (*fighter)->input_bc = 0;
        (*fighter)->secondary_command_flags = 0;
        ++fighter;
    } while (--count != 0);
}

void __fastcall clear_fighter_input(CBattleManagerBase *context)
{
    Character *volatile *fighter = context->fighters;
    int count = 2;
    do {
        (*fighter)->previous_input.horizontal = 0;
        (*fighter)->input_horizontal = 0;
        (*fighter)->previous_input.vertical = 0;
        (*fighter)->input_vertical = 0;
        (*fighter)->previous_input.buttons[InputButtonA] = 0;
        (*fighter)->released_a = 0;
        (*fighter)->input_a = 0;
        (*fighter)->previous_input.buttons[InputButtonB] = 0;
        (*fighter)->released_b = 0;
        (*fighter)->input_b = 0;
        (*fighter)->previous_input.buttons[InputButtonC] = 0;
        (*fighter)->released_c = 0;
        (*fighter)->input_c = 0;
        (*fighter)->previous_input.buttons[InputButtonD] = 0;
        (*fighter)->released_d = 0;
        (*fighter)->input_d = 0;
        (*fighter)->previous_input.buttons[InputButtonAB] = 0;
        (*fighter)->released_ab = 0;
        (*fighter)->input_ab = 0;
        (*fighter)->previous_input.buttons[InputButtonBC] = 0;
        (*fighter)->released_bc = 0;
        (*fighter)->input_bc = 0;
        (*fighter)->secondary_command_flags = 0;
        (*fighter)->primary_command_flags = 0;
        ++fighter;
    } while (--count != 0);
}

} // namespace th105
