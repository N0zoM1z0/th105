#include "InputManager.hpp"
#include "BattleControlWord.hpp"

void CInputManagerEx::update_player_input_counters_from_raw()
{
    using namespace th105;

    if (use_injected_input) {
        {
            unsigned short initial_mask = injected_mask;
            if (initial_mask & PLAYER_INPUT_LEFT) {
                if (hold.horizontal > 0)
                    hold.horizontal = 0;
                --hold.horizontal;
            } else if (initial_mask & PLAYER_INPUT_RIGHT) {
                if (hold.horizontal < 0)
                    hold.horizontal = 0;
                ++hold.horizontal;
            } else {
                hold.horizontal = 0;
            }

            if (initial_mask & PLAYER_INPUT_UP) {
                if (hold.vertical > 0)
                    hold.vertical = 0;
                --hold.vertical;
            } else if (initial_mask & PLAYER_INPUT_DOWN) {
                if (hold.vertical < 0)
                    hold.vertical = 0;
                ++hold.vertical;
            } else {
                hold.vertical = 0;
            }

            if (initial_mask & PLAYER_INPUT_A)
                ++hold.buttons[th105::InputButtonA];
            else
                hold.buttons[th105::InputButtonA] = 0;
        }

        // Injected input reloads B, C and D from the low byte, then tests AB through
        // button 7 as words.
        unsigned char *mask_bytes = reinterpret_cast<unsigned char *>(&injected_mask);
        if (mask_bytes[0] & PLAYER_INPUT_B)
            ++hold.buttons[th105::InputButtonB];
        else
            hold.buttons[th105::InputButtonB] = 0;
        if (mask_bytes[0] & PLAYER_INPUT_C)
            ++hold.buttons[th105::InputButtonC];
        else
            hold.buttons[th105::InputButtonC] = 0;
        if (mask_bytes[0] & PLAYER_INPUT_D)
            ++hold.buttons[th105::InputButtonD];
        else
            hold.buttons[th105::InputButtonD] = 0;
        if (*reinterpret_cast<unsigned short *>(mask_bytes) & PLAYER_INPUT_AB)
            ++hold.buttons[th105::InputButtonAB];
        else
            hold.buttons[th105::InputButtonAB] = 0;
        if (*reinterpret_cast<unsigned short *>(mask_bytes) & PLAYER_INPUT_BC)
            ++hold.buttons[th105::InputButtonBC];
        else
            hold.buttons[th105::InputButtonBC] = 0;
        if (*reinterpret_cast<unsigned short *>(mask_bytes) & PLAYER_INPUT_START)
            ++hold.buttons[th105::InputButtonStart];
        else
            hold.buttons[th105::InputButtonStart] = 0;
        if (*reinterpret_cast<unsigned short *>(mask_bytes) & PLAYER_INPUT_BUTTON_7)
            ++hold.buttons[InputButton7];
        else
            hold.buttons[InputButton7] = 0;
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
            resolved_mask |= (PLAYER_INPUT_A << i);
    }
}
