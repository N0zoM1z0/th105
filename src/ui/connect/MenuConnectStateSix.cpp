#include "MenuConnectStateRuntime.hpp"

namespace th105 {

bool CMenuConnect::update_profile_choice()
{
    std::string selected;
    std::string alternate;
    switch (select_profile(&selected, &alternate)) {
    case MenuEditConfirmed:
        if (get_player_slot_record(0)->load_profile(selected.c_str())) {
            get_player_slot_record(0)->set_name_color(160, 160, 255);
            close_config_menu();
            state = ConnectMain;
        }
        break;
    case MenuEditCancelled:
        state = ConnectMain;
        break;
    default:
        break;
    }
    return true;
}

} // namespace th105
