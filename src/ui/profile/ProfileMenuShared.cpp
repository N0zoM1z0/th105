#include "input/InputButtonIndex.hpp"
#include "ui/menu/Menu.hpp"
#include "ui/design/DesignObjects.hpp"
#include "ui/replay/FileList.hpp"
#include "ProfileUiInfrastructure.hpp"
#include "ProfileUiFont.hpp"
#include "ui/scene/Title.hpp"
#include "ui/select/UiMenuStackControl.hpp"
#include "audio/SystemSounds.hpp"
#include "input/MenuInput.hpp"
#include "input/DirectInputScanCodes.hpp"

namespace th105 {

void Menu::show_profile_result(const char *message)
{
    g_title_resource_manager.release_title_resource_handle(g_profile_message_texture);

    g_profile_message_texture =
        g_title_resource_manager.create_text_texture(message, &g_profile_ui_font, 512, 32, 0, 0);

    g_profile_message_sprite.set_texture(g_profile_message_texture, 0, 0, 307, 18);
    g_profile_message_main->enabled = true;
}

void Menu::show_profile_message(const char *message, bool alternate)
{
    g_title_resource_manager.release_title_resource_handle(g_profile_message_texture);

    g_profile_message_texture =
        g_title_resource_manager.create_text_texture(message, &g_profile_ui_font, 512, 32, 0, 0);

    g_profile_message_sprite.set_texture(g_profile_message_texture, 0, 0, 307, 18);
    g_profile_message_main->enabled = true;
    g_profile_second_choice_selected->enabled = !alternate;
    g_profile_first_choice_idle->enabled = g_profile_second_choice_selected->enabled;
    g_profile_first_choice_selected->enabled = alternate;
    g_profile_second_choice_idle->enabled = alternate;
    g_profile_message_cursor.selection = !alternate;
}

int Menu::select_profile(std::string *selected, std::string *alternate)
{
    int const horizontal = g_active_menu_input->hold.horizontal;
    if (horizontal == 1) {
        play_system_sound(SystemSoundCursor);
        g_profile_list_cursor.move_page_forward();
    } else if (horizontal == -1) {
        play_system_sound(SystemSoundCursor);
        g_profile_list_cursor.move_page_backward();
    } else if (g_profile_list_cursor.update()) {
        play_system_sound(SystemSoundCursor);
    }

    if (g_active_menu_input->hold.buttons[InputButtonA] == 1) {
        play_system_sound(SystemSoundConfirm);
        const std::string *row = g_profile_list.row_at(g_profile_list_cursor.selection);
        std::string &chosen = selected->assign(*row, 0, std::string::npos);
        alternate->assign(chosen, 0, std::string::npos);
        g_profile_list.trim_item_text(alternate);
        return MenuEditConfirmed;
    }

    if (g_active_menu_input->hold.buttons[InputButtonB] == 1 ||
        is_menu_initial_press(ScanEscape, false, false, false)) {
        play_system_sound(SystemSoundCancel);
        return MenuEditCancelled;
    }
    return MenuEditPending;
}

} // namespace th105
