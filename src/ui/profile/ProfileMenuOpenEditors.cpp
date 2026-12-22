#include "ProfileMenu.hpp"
#include "audio/IndexedSoundEvents.hpp"
#include "ProfileSubmenus.hpp"


namespace th105 {

void __cdecl install_menu_object(void *object);

bool CProfileMenu::update_deck_edit()
{
    guides[GUIDE_PROFILE_LIST].visible = true;
    switch (select_profile(&selected_filename, &selected_stem)) {
    case MenuEditConfirmed: {
        const char *profile_path = selected_filename.c_str();
        if (profile_to_edit.load_profile(profile_path)) {
            profile_to_edit.set_name_color(160, 160, 255);
            CProfileCharacterSelect *menu =
                new CProfileCharacterSelect(&profile_to_edit);
            install_menu_object(menu);
        }
        return true;
    }
    case MenuEditCancelled:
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
    case MenuEditConfirmed: {
        const char *profile_path = selected_filename.c_str();
        if (profile_to_edit.load_profile(profile_path)) {
            dispatch_indexed_event(SystemSoundConfirm);
            profile_to_edit.set_name_color(160, 160, 255);
            CProfileKeyConfig *menu = new CProfileKeyConfig(&profile_to_edit, -1);
            install_menu_object(menu);
        }
        return true;
    }
    case MenuEditCancelled:
        operation = OP_ACTION_LIST;
        return true;
    default:
        return true;
    }
}

} // namespace th105
