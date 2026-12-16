#include "ui/CNumberRuntime.hpp"
#include "MenuConnect.hpp"
#include "ui/MenuConnectStateRuntime.hpp"
#include "ui/Title.hpp"
#include "ui/UiPrimitives.hpp"
#include "config/GameConfig.hpp"
#include <deque>
#include <string>
namespace th105 {
extern "C" void __stdcall render_menu_list(bool);
extern UiDesignObject *g_profile_message_main;
void CMenuConnect::render()
{
    if (state_008 == 6) {
        render_menu_list(true);
    } else {
        render_menu_list(false);
        UiDesignObject *item = items_040[cursor_3bc.selection];
        render_cursor(item->x, static_cast<float>(item->y + 8.0), 256.0f);
    }
    design_00c.render();
    render_profile_menu_footer();
    switch (state_008) {
        case 1: if (!substate_009) {
            float x = static_cast<float>(g_profile_message_main->x + 192.0);
            float y = static_cast<float>(g_profile_message_main->y + 32.0);
            number_108.render(port_428, x, y, 5, 0);
            sprite_1d4.render(static_cast<float>(x - 14 * (4 - cursor_3f8.selection)), y);
        } break;
        case 2: if (!substate_009) {
            float x = static_cast<float>(g_profile_message_main->x + 32.0);
            float y = static_cast<float>(g_profile_message_main->y + 32.0);
            sprite_268.render(x, y);
            double first_x = x + 42.0;
            for (int i = 0; i < 4; ++i)
                number_108.render(address_parts_420[i], static_cast<float>(i * 49.0 + first_x), y, 3, 0);
            number_108.render(port_428, static_cast<float>(x + 266.0), y, 5, 0);
            int column = 2 * cursor_3f8.selection + (cursor_3f8.selection >= 3) + (cursor_3f8.selection >= 6) + (cursor_3f8.selection >= 9) + (cursor_3f8.selection >= 12);
            sprite_1d4.render(static_cast<float>(column * 7.0 + (x + 14.0)), y);
        } break;
        case 3: case 4: if (!substate_009) {
            float x = static_cast<float>(g_profile_message_main->x + 300.0 - 256.0);
            float y = static_cast<float>(g_profile_message_main->y + 40.0);
            tile_300.render(x, y, 0, list_index_3f0);
        } break;
        default: break;
    }
    for (int i = 0; i < 8; ++i)
        guides_c4c[i].render();
}
}
