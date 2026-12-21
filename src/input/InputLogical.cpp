#include "InputManager.hpp"
#include "BattleControlWord.hpp"

void CInputManagerEx::update_player_input_counters_from_raw()
{
    using namespace th105;

    if (use_injected_input) {
        int zero = 0;
        int decrement = -1;
        int increment = 1;

        {
            unsigned short initial_mask = injected_mask;
            if (initial_mask & PLAYER_INPUT_LEFT) {
                if (hold.horizontal > zero)
                    hold.horizontal = zero;
                hold.horizontal += decrement;
            } else if (initial_mask & PLAYER_INPUT_RIGHT) {
                if (hold.horizontal < zero)
                    hold.horizontal = zero;
                hold.horizontal += increment;
            } else {
                hold.horizontal = zero;
            }

            if (initial_mask & PLAYER_INPUT_UP) {
                if (hold.vertical > zero)
                    hold.vertical = zero;
                hold.vertical += decrement;
            } else if (initial_mask & PLAYER_INPUT_DOWN) {
                if (hold.vertical < zero)
                    hold.vertical = zero;
                hold.vertical += increment;
            } else {
                hold.vertical = zero;
            }

            if (initial_mask & PLAYER_INPUT_A)
                hold.buttons[InputButtonA] += increment;
            else
                hold.buttons[InputButtonA] = zero;
        }

        // The native injection path reloads B, C and D from the low byte,
        // then tests AB through button 7 as full words.
        unsigned char *mask_bytes = reinterpret_cast<unsigned char *>(
            &injected_mask);
        if (mask_bytes[0] & PLAYER_INPUT_B)
            hold.buttons[InputButtonB] += increment;
        else
            hold.buttons[InputButtonB] = zero;
        if (mask_bytes[0] & PLAYER_INPUT_C)
            hold.buttons[InputButtonC] += increment;
        else
            hold.buttons[InputButtonC] = zero;
        if (mask_bytes[0] & PLAYER_INPUT_D)
            hold.buttons[InputButtonD] += increment;
        else
            hold.buttons[InputButtonD] = zero;
        if (*reinterpret_cast<unsigned short *>(mask_bytes) & PLAYER_INPUT_AB)
            hold.buttons[InputButtonAB] += increment;
        else
            hold.buttons[InputButtonAB] = zero;
        if (*reinterpret_cast<unsigned short *>(mask_bytes) & PLAYER_INPUT_BC)
            hold.buttons[InputButtonBC] += increment;
        else
            hold.buttons[InputButtonBC] = zero;
        if (*reinterpret_cast<unsigned short *>(mask_bytes) & PLAYER_INPUT_START)
            hold.buttons[InputButtonStart] += increment;
        else
            hold.buttons[InputButtonStart] = zero;
        if (*reinterpret_cast<unsigned short *>(mask_bytes) & PLAYER_INPUT_BUTTON_7)
            hold.buttons[InputButton7] += increment;
        else
            hold.buttons[InputButton7] = zero;
        resolved_mask = *reinterpret_cast<unsigned short *>(mask_bytes);
        return;
    }

    CInputManager::update_player_input_counters_from_raw();
    resolved_mask = 0;
    if (hold.horizontal < 0)
        resolved_mask |= PLAYER_INPUT_LEFT;
    else if (hold.horizontal > 0)
        resolved_mask |= PLAYER_INPUT_RIGHT;
    if (hold.vertical < 0)
        resolved_mask |= PLAYER_INPUT_UP;
    else if (hold.vertical > 0)
        resolved_mask |= PLAYER_INPUT_DOWN;
    for (unsigned i = 0; i < InputButtonCount; i++) {
        if (hold.buttons[i] != 0)
            resolved_mask |= static_cast<unsigned short>(PLAYER_INPUT_A << i);
    }
}
