#include "input/InputButtonIndex.hpp"
#include "ui/menu/Menu.hpp"
#include "ui/design/DesignObjects.hpp"
#include "ui/replay/FileList.hpp"
#include "ProfileUiInfrastructure.hpp"
#include "ProfileUiFont.hpp"
#include "ui/scene/Title.hpp"
#include "ui/select/UiMenuStackControl.hpp"
#include "audio/IndexedSoundEvents.hpp"
#include "input/MenuInputRuntime.hpp"
#include "input/DirectInputScanCodes.hpp"

namespace th105 {

void Menu::show_profile_result(const char *message)
{
    g_title_resource_manager.release_title_resource_handle(
        g_profile_message_texture);

    g_profile_message_texture =
        g_title_resource_manager.create_text_texture(
            message, &g_profile_ui_font, 512, 32, 0, 0);

    g_profile_message_sprite.set_texture(
        g_profile_message_texture, 0, 0, 307, 18);
    g_profile_message_main->enabled = true;
}

void Menu::show_profile_message(const char *message, bool alternate)
{
    g_title_resource_manager.release_title_resource_handle(
        g_profile_message_texture);

    g_profile_message_texture =
        g_title_resource_manager.create_text_texture(
            message, &g_profile_ui_font, 512, 32, 0, 0);

    g_profile_message_sprite.set_texture(
        g_profile_message_texture, 0, 0, 307, 18);
    g_profile_message_main->enabled = true;
    g_profile_message_choice_b->enabled = !alternate;
    g_profile_message_choice_c->enabled =
        g_profile_message_choice_b->enabled;
    g_profile_message_choice_a->enabled = alternate;
    g_profile_message_choice_d->enabled = alternate;
    g_profile_message_cursor.selection = !alternate;
}

int Menu::select_profile(std::string *selected, std::string *alternate)
{
    int const horizontal = g_active_menu_input->hold.horizontal;
    if (horizontal == 1) {
        dispatch_indexed_event(SystemSoundCursor);
        g_profile_global_cursor.move_page_forward();
    } else if (horizontal == -1) {
        dispatch_indexed_event(SystemSoundCursor);
        g_profile_global_cursor.move_page_backward();
    } else if (g_profile_global_cursor.update()) {
        dispatch_indexed_event(SystemSoundCursor);
    }

    if (g_active_menu_input->hold.buttons[InputButtonA] == 1) {
        dispatch_indexed_event(SystemSoundConfirm);
        const std::string *row =
            g_profile_ui_files.row_at(g_profile_global_cursor.selection);
        std::string &chosen = selected->assign(*row, 0, std::string::npos);
        alternate->assign(chosen, 0, std::string::npos);
        g_profile_ui_files.trim_item_text(alternate);
        return MenuEditConfirmed;
    }

    if (g_active_menu_input->hold.buttons[InputButtonB] == 1 ||
        is_menu_initial_press(ScanEscape, false, false, false)) {
        dispatch_indexed_event(SystemSoundCancel);
        return MenuEditCancelled;
    }
    return MenuEditPending;
}

} // namespace th105
