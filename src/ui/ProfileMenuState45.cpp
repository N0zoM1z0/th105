#include "ProfileMenu.hpp"

extern "C" const char profile_copy_prompt_suffix[] = " \x82\xf0\x83\x52\x83\x73\x81\x5b\x82\xb5\x82\xdc\x82\xb7\x82\xa9\x81\x48";
extern "C" const char profile_delete_prompt_suffix[] = " \x82\xf0\x8d\xed\x8f\x9c\x82\xb5\x82\xdc\x82\xb7\x82\xa9\x81\x48";
extern "C" int __cdecl update_profile_confirmation();
extern "C" int __cdecl update_profile_message();
th105::ProfileStringTemporary __cdecl concatenate_profile_string(
    const th105::MenuString28 &value,
    const char *suffix);

namespace th105 {

bool CProfileMenu::update_state_four()
{
    switch (substate) {
    case 0:
        guides[4].visible = true;
        switch (select_profile(&string_518, &string_534)) {
        case 1:
            reinterpret_cast<MenuString28 *>(&string_588)->assign(
                concatenate_profile_string(
                    *reinterpret_cast<MenuString28 *>(&string_534),
                    profile_copy_prompt_suffix));
            show_profile_message(string_588.c_str(), 0);
            substate = 3;
            return true;
        case 2:
            state_340 = 0;
            return true;
        }
        break;
    case 1:
    case 2:
        guides[2].visible = true;
        if (update_profile_confirmation() != 0)
            substate = 0;
        break;
    case 3:
        guides[3].visible = true;
        switch (update_profile_message()) {
        case 2:
        case 4:
            substate = 0;
            break;
        case 3:
            substate = commit_state_four() ? 1 : 2;
            break;
        default:
            return true;
        }
        break;
    }
    return true;
}

bool CProfileMenu::update_state_five()
{
    switch (substate) {
    case 0:
        guides[4].visible = true;
        switch (select_profile(&string_518, &string_534)) {
        case 1:
            reinterpret_cast<MenuString28 *>(&string_588)->assign(
                concatenate_profile_string(
                    *reinterpret_cast<MenuString28 *>(&string_534),
                    profile_delete_prompt_suffix));
            show_profile_message(string_588.c_str(), 0);
            substate = 3;
            return true;
        case 2:
            state_340 = 0;
            return true;
        }
        break;
    case 1:
    case 2:
        guides[2].visible = true;
        if (update_profile_confirmation() != 0)
            substate = 0;
        break;
    case 3:
        guides[3].visible = true;
        switch (update_profile_message()) {
        case 2:
        case 4:
            substate = 0;
            break;
        case 3:
            substate = commit_state_five() ? 1 : 2;
            break;
        default:
            return true;
        }
        break;
    }
    return true;
}

} // namespace th105
