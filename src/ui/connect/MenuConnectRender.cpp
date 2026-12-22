#include "ui/design/CNumberRuntime.hpp"
#include "ui/design/DesignObjects.hpp"
#include "MenuConnect.hpp"
#include "ui/connect/MenuConnectStateRuntime.hpp"
#include "ui/scene/Title.hpp"
#include "config/GameConfig.hpp"
#include <deque>
#include <string>
namespace th105 {
extern "C" void __stdcall render_menu_list(bool);
void CMenuConnect::render()
{
    if (state == ConnectProfileSelect) {
        render_menu_list(true);
    } else {
        render_menu_list(false);
        ::CDesignObjectBase *item = items[main_cursor.selection];
        render_cursor(item->position_x, static_cast<float>(item->position_y + 8.0), 256.0f);
    }
    design.render();
    render_profile_menu_footer();
    switch (state) {
        case ConnectHost: if (!substate) {
            float x = static_cast<float>(g_profile_message_main->position_x + 192.0);
            float y = static_cast<float>(g_profile_message_main->position_y + 32.0);
            number.render(port, x, y, 5, 0);
            column_marker.render(static_cast<float>(x - 14 * (4 - editor_cursors[0].selection)), y);
        } break;
        case ConnectJoinByAddress: if (!substate) {
            float x = static_cast<float>(g_profile_message_main->position_x + 32.0);
            float y = static_cast<float>(g_profile_message_main->position_y + 32.0);
            address_frame.render(x, y);
            double first_x = x + 42.0;
            for (int i = 0; i < 4; ++i)
                number.render(address[i], static_cast<float>(i * 49.0 + first_x), y, 3, 0);
            number.render(port, static_cast<float>(x + 266.0), y, 5, 0);
            int column = 2 * editor_cursors[0].selection + (editor_cursors[0].selection >= 3) +
                         (editor_cursors[0].selection >= 6) + (editor_cursors[0].selection >= 9) +
                         (editor_cursors[0].selection >= 12);
            column_marker.render(static_cast<float>(column * 7.0 + (x + 14.0)), y);
        } break;
        case ConnectJoinFromList: case ConnectJoinFromHistory: if (!substate) {
            float x = static_cast<float>(g_profile_message_main->position_x + 300.0 - 256.0);
            float y = static_cast<float>(g_profile_message_main->position_y + 40.0);
            list_tile.render(x, y, 0, list_cursor.selection);
        } break;
        default: break;
    }
    for (int i = 0; i < 8; ++i)
        guides[i].render();
}
}
