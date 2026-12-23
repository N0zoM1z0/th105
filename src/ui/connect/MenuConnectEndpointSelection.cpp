#include "input/InputButtonIndex.hpp"
#include "audio/IndexedSoundEvents.hpp"
#include "ui/connect/MenuConnectState.hpp"
#include "ui/design/DesignObjects.hpp"
#include "input/Input.hpp"
#include "input/InputCluster.hpp"
#include <deque>
#include <string>
#include "input/DirectInputScanCodes.hpp"
#include "ui/connect/MenuConnectText.hpp"
namespace th105 {
void CMenuConnect::begin_address_edit()
{
    show_profile_result(connect_endpoint_edit_prompt);
    CInputManager *input = get_combined_menu_input();
    MenuCursorState &column = editor_cursors[0];
    if (input != 0)
        column.input_counter = &input->hold.horizontal;
    else
        column.input_counter = 0;
    column.selection = 0;
    column.window_start = 0;
    column.item_count = 17;
    column.page_size = 0;
    MenuCursorState &digit = editor_cursors[1];
    if (input != 0)
        digit.input_counter = &input->hold.vertical;
    else
        digit.input_counter = 0;
    digit.selection = 0;
    digit.window_start = 0;
    digit.page_size = 0;
    digit.item_count = 10;
    digit.selection = 9 - address[0] / 100 % 10;
}
int CMenuConnect::select_list_entry()
{
    if (list_cursor.update()) {
        dispatch_indexed_event(SystemSoundCursor);
    } else if (get_combined_menu_hold_counters()->buttons[InputButtonA] == 1) {
        g_profile_message_main->enabled = false;
        dispatch_indexed_event(SystemSoundConfirm);
        parse_endpoint(list_rows[list_cursor.selection]);
        return MenuEditConfirmed;
    } else if (get_combined_menu_hold_counters()->buttons[InputButtonB] == 1 ||
               is_menu_initial_press(ScanEscape, 0, 0, 0)) {
        g_profile_message_main->enabled = false;
        dispatch_indexed_event(SystemSoundCancel);
        return MenuEditCancelled;
    }
    return MenuEditPending;
}
}
