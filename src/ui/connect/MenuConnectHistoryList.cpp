#include "MenuConnect.hpp"
#include "input/InputSelection.hpp"
#include "input/InputCluster.hpp"
#include "ui/profile/ProfileUiFont.hpp"
#include "ui/scene/Title.hpp"
#include "ui/design/Tile.hpp"
#ifndef TH105_MENU_CURSOR_BINDINGS_ELSEWHERE
#include "ui/menu/MenuCursorBindings.cpp"
#endif
#include <deque>
#include <string>

namespace th105 {

bool CMenuConnect::load_history_list()
{
    g_title_resource_manager.release_title_resource_handle(list_texture.value);
    list_texture = 0;
    list_rows.clear();
    if (config->connect_history.size() == 0)
        return false;

    std::string text;
    for (unsigned i = 0; i < config->connect_history.size(); ++i) {
        list_rows.push_back(config->connect_history[i]);
        text += config->connect_history[i] + "<br>";
    }
    list_texture = g_title_resource_manager
                       .create_text_texture(text.c_str(), &g_profile_ui_font, 256, 256, 0, 0)
                       .value;
    list_tile.set_texture(list_texture, 0, 0, 256, 16);
    list_cursor.bind_vertical(get_combined_menu_input(), list_rows.size(), 1);
    return true;
}

} // namespace th105
