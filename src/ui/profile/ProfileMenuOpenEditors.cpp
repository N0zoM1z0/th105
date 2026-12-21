#include "ProfileMenu.hpp"
#include "audio/IndexedSoundEvents.hpp"
#include "ProfileSubmenus.hpp"


namespace th105 {

void __cdecl install_menu_object(void *object);

bool CProfileMenu::update_deck_edit()
{
    guides[GUIDE_PROFILE_LIST].visible = true;
    switch (select_profile(&selected_filename, &selected_stem)) {
    case 1: {
        const char *profile_path = selected_filename.c_str();
        PlayerSlotRecord *player =
            reinterpret_cast<PlayerSlotRecord *>(&base_data);
        if (player->load_profile(profile_path)) {
            player->set_name_color(160, 160, 255);
            CProfileCharacterSelect *menu =
                new CProfileCharacterSelect(player);
            install_menu_object(menu);
        }
        return true;
    }
    case 2:
        operation = OP_ACTION_LIST;
        return true;
    default:
        return true;
    }
}

bool CProfileMenu::update_key_config()
{
    guides[GUIDE_PROFILE_LIST].visible = true;
    switch (select_profile(&selected_filename, &selected_stem)) {
    case 1: {
        const char *profile_path = selected_filename.c_str();
        PlayerSlotRecord *player =
            reinterpret_cast<PlayerSlotRecord *>(&base_data);
        if (player->load_profile(profile_path)) {
            dispatch_indexed_event(0x28);
            player->set_name_color(160, 160, 255);
            CProfileKeyConfig *menu = new CProfileKeyConfig(player, -1);
            install_menu_object(menu);
        }
        return true;
    }
    case 2:
        operation = OP_ACTION_LIST;
        return true;
    default:
        return true;
    }
}

} // namespace th105
