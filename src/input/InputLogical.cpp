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
                hold.buttons[th105::InputButtonA] += increment;
            else
                hold.buttons[th105::InputButtonA] = zero;
        }

        // The native injection path reloads B, C and D from the low byte,
        // then tests AB through button 7 as full words.
        unsigned char *mask_bytes = reinterpret_cast<unsigned char *>(
            &injected_mask);
        if (mask_bytes[0] & PLAYER_INPUT_B)
            hold.buttons[th105::InputButtonB] += increment;
        else
            hold.buttons[th105::InputButtonB] = zero;
        if (mask_bytes[0] & PLAYER_INPUT_C)
            hold.buttons[th105::InputButtonC] += increment;
        else
            hold.buttons[th105::InputButtonC] = zero;
        if (mask_bytes[0] & PLAYER_INPUT_D)
            hold.buttons[th105::InputButtonD] += increment;
        else
            hold.buttons[th105::InputButtonD] = zero;
        if (*reinterpret_cast<unsigned short *>(mask_bytes) & PLAYER_INPUT_AB)
            hold.buttons[th105::InputButtonAB] += increment;
        else
            hold.buttons[th105::InputButtonAB] = zero;
        if (*reinterpret_cast<unsigned short *>(mask_bytes) & PLAYER_INPUT_BC)
            hold.buttons[th105::InputButtonBC] += increment;
        else
            hold.buttons[th105::InputButtonBC] = zero;
        if (*reinterpret_cast<unsigned short *>(mask_bytes) & PLAYER_INPUT_START)
            hold.buttons[th105::InputButtonStart] += increment;
        else
            hold.buttons[th105::InputButtonStart] = zero;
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
