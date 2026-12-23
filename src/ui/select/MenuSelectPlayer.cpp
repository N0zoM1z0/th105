#include "MenuSelect.hpp"
#include "ui/design/DesignObjects.hpp"

#include "input/InputSelection.hpp"
#include "ui/menu/ConfigClose.hpp"

namespace th105 {

bool CMenuSelect::update_player_assignment()
{
    guides[1].visible = true;

    int index = 0;
    ::CDesignObjectBase **item = items;
    do {
        if (cursor.selection == index)
            (*item)->set_color(0xFFFFFFFF);
        else
            (*item)->set_color(0xFF808080);
        ++index;
        ++item;
    } while (index < 8);

    std::string selected;
    std::string alternate;
    switch (select_profile(&selected, &alternate)) {
    case MenuEditConfirmed: {
        const char *profile = selected.c_str();
        if (get_player_slot_record(active_player)->load_profile(
                profile)) {
            if (active_player == 0)
                get_player_slot_record(0)->set_name_color(
                    0xA0, 0xA0, 0xFF);
            else
                get_player_slot_record(active_player)->set_name_color(
                    0xFF, 0x80, 0x80);

            invalidate_selected_input(active_player);
            if (active_player == 0)
                rebind_selected_input(0, 0);
            else if (active_player == 1)
                rebind_selected_input(1, 1);
            close_config_menu();
            step = 0;
        }
        break;
    }
    case MenuEditCancelled:
        step = 0;
        break;
    }
    return true;
}

} // namespace th105
