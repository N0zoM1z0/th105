#include "ui/profile/ProfileSubmenus.hpp"
#include "audio/IndexedSoundEvents.hpp"
#include "input/InputManager.hpp"
#include <stdlib.h>
namespace th105 {
bool CProfileKeyConfig::capture_binding()
{
    if (next_binding_row >= CAPTURE_ROWS)
        return false;
    bool input_down = false;
    for (int key = 1; key < 255; ++key) {
        if (key != SCAN_KANJI && g_direct_input_backend.is_raw_key_down(key)) {
            input_down = true;
            if (held_input_ticks == 0 && next_binding_row < CAPTURE_ROWS) {
                if (draft.source_id != -1) {
                    for (int i = 0; i < CAPTURE_ROWS; ++i)
                        draft.codes[i] = -1;
                    next_binding_row = 0;
                    draft.source_id = -1;
                }
                bool duplicate = false;
                for (int i = 0; i < next_binding_row; ++i)
                    if (draft.codes[i] == key)
                        duplicate = true;
                if (!duplicate) {
                    draft.codes[next_binding_row] = key;
                    ++next_binding_row;
                    dispatch_indexed_event(SystemSoundConfirm);
                }
            }
        }
    }
    for (int pad = 0; pad < g_direct_input_backend.gamepad_count; ++pad) {
        if (abs(g_direct_input_backend.get_gamepad_state(pad)->x) <= CAPTURE_AXIS_CENTER_LIMIT &&
            abs(g_direct_input_backend.get_gamepad_state(pad)->y) <= CAPTURE_AXIS_CENTER_LIMIT) {
            for (int button = 0; button < 16; ++button) {
                if (g_direct_input_backend.get_gamepad_state(pad)->buttons[button]) {
                    input_down = true;
                    if (held_input_ticks == 0 && next_binding_row < CAPTURE_ROWS) {
                        if (draft.source_id < 0 || next_binding_row < DIRECTION_ROWS) {
                            for (int i = 0; i < CAPTURE_ROWS; ++i)
                                draft.codes[i] = -1;
                            draft.source_id = pad;
                            next_binding_row = DIRECTION_ROWS;
                            dispatch_indexed_event(SystemSoundConfirm);
                            break;
                        }
                        bool duplicate = false;
                        for (int i = DIRECTION_ROWS; i < next_binding_row; ++i)
                            if (draft.codes[i] == button)
                                duplicate = true;
                        if (!duplicate) {
                            draft.codes[next_binding_row] = button;
                            ++next_binding_row;
                            dispatch_indexed_event(SystemSoundConfirm);
                            if (next_binding_row - DIRECTION_ROWS >=
                                g_direct_input_backend.get_gamepad_button_count(pad))
                                next_binding_row = CAPTURE_ROWS;
                        }
                    }
                }
            }
        } else {
            input_down = true;
            if (held_input_ticks == 0 &&
                (draft.source_id < 0 || next_binding_row < DIRECTION_ROWS)) {
                draft.source_id = pad;
                next_binding_row = DIRECTION_ROWS;
                dispatch_indexed_event(SystemSoundConfirm);
                for (int i = DIRECTION_ROWS; i < CAPTURE_ROWS; ++i)
                    draft.codes[i] = -1;
            }
        }
    }
    if (input_down) {
        ++held_input_ticks;
    } else {
        held_input_ticks = 0;
        if (next_binding_row == CAPTURE_ROWS)
            return false;
    }
    return true;
}
} // namespace th105
