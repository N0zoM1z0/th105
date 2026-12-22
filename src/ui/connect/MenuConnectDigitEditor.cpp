#include "input/InputButtonIndex.hpp"
#include "MenuConnectStateRuntime.hpp"
#include "ui/menu/MenuCursor.hpp"
#include "ui/design/DesignObjects.hpp"
#include "audio/IndexedSoundEvents.hpp"
#include "input/MenuInputRuntime.hpp"
#include <stddef.h>
#include "input/DirectInputScanCodes.hpp"
namespace th105 {
// The address editor: twelve address digits, then five port digits.
int CMenuConnect::edit_address()
{
    MenuCursorState *cursor = editor_cursors;
    unsigned char changed = static_cast<unsigned char>(
        cursor[0].update() | (cursor[1].update() * 2));
    bool editing_address = editor_cursors[0].selection < 12;
    int part, digit;
    if (editing_address) {
        digit = 2 - editor_cursors[0].selection % 3;
        part = editor_cursors[0].selection / 3;
    } else {
        digit = 16 - editor_cursors[0].selection;
        part = 4;
    }
    if (changed & 1) {
        dispatch_indexed_event(SystemSoundCursor);
        if (editing_address) {
            int power = 1;
            for (int i=0; i<digit; ++i) power *= 10;
            editor_cursors[1].selection = 9 - address[part] / power % 10;
        } else {
            int power = 1;
            for (int i=0; i<digit; ++i) power *= 10;
            editor_cursors[1].selection = 9 - port / power % 10;
        }
    } else if (changed & 2) {
        dispatch_indexed_event(SystemSoundCursor);
        if (editing_address) {
            unsigned value = address[part];
            address[part] = 0;
            unsigned power = 1;
            for (int i=0; i<3; ++i) {
                if (i == digit)
                    address[part] += static_cast<unsigned short>((9-editor_cursors[1].selection)*power);
                else
                    address[part] += static_cast<unsigned short>((value%10)*power);
                value /= 10;
                power *= 10;
            }
        } else {
            unsigned value = port;
            port = 0;
            unsigned power = 1;
            for (int i=0; i<5; ++i) {
                if (i == digit)
                    port += (9-editor_cursors[1].selection)*power;
                else
                    port += (value%10)*power;
                value /= 10;
                power *= 10;
            }
        }
    } else if (get_combined_menu_hold_counters()->buttons[InputButtonA] == 1) {
        g_profile_message_main->enabled = false;
        dispatch_indexed_event(SystemSoundConfirm);
        return MenuEditConfirmed;
    } else if (get_combined_menu_hold_counters()->buttons[InputButtonB] == 1 || is_menu_initial_press(ScanEscape,0,0,0)) {
        g_profile_message_main->enabled = false;
        dispatch_indexed_event(SystemSoundCancel);
        return MenuEditCancelled;
    }
    return MenuEditPending;
}
int CMenuConnect::edit_port()
{
    MenuCursorState *cursor = editor_cursors;
    unsigned char changed = static_cast<unsigned char>(
        cursor[0].update() | (cursor[1].update() * 2));
    if (changed & 1) {
        dispatch_indexed_event(SystemSoundCursor);
        int power = 1;
        for (int i=0; i<4-editor_cursors[0].selection; ++i) power *= 10;
        editor_cursors[1].selection = 9 - port / power % 10;
    } else if (changed & 2) {
        dispatch_indexed_event(SystemSoundCursor);
        unsigned value = port;
        int digit = 4-editor_cursors[0].selection;
        port = 0;
        unsigned power = 1;
        for (int i=0; i<5; ++i) {
            if (i == digit)
                port += (9-editor_cursors[1].selection)*power;
            else
                port += (value%10)*power;
            value /= 10;
            power *= 10;
        }
    } else if (get_combined_menu_hold_counters()->buttons[InputButtonA] == 1) {
        g_profile_message_main->enabled = false;
        dispatch_indexed_event(SystemSoundConfirm);
        return MenuEditConfirmed;
    } else if (get_combined_menu_hold_counters()->buttons[InputButtonB] == 1 || is_menu_initial_press(ScanEscape,0,0,0)) {
        g_profile_message_main->enabled = false;
        dispatch_indexed_event(SystemSoundCancel);
        return MenuEditCancelled;
    }
    return MenuEditPending;
}

}
