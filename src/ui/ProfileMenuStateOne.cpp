#include "ProfileMenu.hpp"
extern "C" th105::ProfileNameList g_profile_name_list;
extern "C" const char profile_name_empty[];
extern "C" const char profile_file_extension[];
extern "C" const char profile_copy_suffix[] = " \x82\xc9\x8f\xe3\x8f\x91\x82\xab\x82\xb5\x82\xdc\x82\xb7\x82\xa9\x81\x48";
extern "C" int __cdecl update_profile_confirmation();
extern "C" int __cdecl update_profile_message();
extern template bool std::operator==(const std::string &, const char *);
extern "C" void __cdecl dispatch_indexed_event(unsigned);
th105::ProfileStringTemporary __cdecl concatenate_profile_string(
    const th105::MenuString28 &, const char *);
namespace th105 {
bool CProfileMenu::update_state_one()
{
    switch (substate) {
    case 0: {
        guides[1].visible = true;
        signed char result = editor.update_selection();
        if (result > 0) {
            dispatch_indexed_event(0x28);
            label->enabled = false;
            editor.read_profile_name(reinterpret_cast<MenuString28 *>(&string_56c));
            if (!(string_56c == profile_name_empty)) {
                reinterpret_cast<MenuString28 *>(&string_550)->assign(
                    concatenate_profile_string(*reinterpret_cast<MenuString28 *>(&string_56c), profile_file_extension));
                if (g_profile_name_list.contains(reinterpret_cast<MenuString28 *>(&string_550))) {
                    reinterpret_cast<MenuString28 *>(&string_588)->assign(
                        concatenate_profile_string(*reinterpret_cast<MenuString28 *>(&string_56c), profile_copy_suffix));
                    show_profile_message(string_588.c_str(), 0);
                    substate = 3;
                } else {
                    substate = commit_state_one() ? 1 : 2;
                }
            } else {
                state_340 = 0;
                return true;
            }
        } else if (result < 0) {
            dispatch_indexed_event(0x29);
            label->enabled = false;
            state_340 = 0;
            return true;
        }
        break;
    }
    case 1:
    case 2:
        guides[2].visible = true;
        if (update_profile_confirmation() != 0) state_340 = 0;
        break;
    case 3:
        guides[3].visible = true;
        switch (update_profile_message()) {
        case 2:
        case 4:
            state_340 = 0;
            break;
        case 3:
            substate = commit_state_one() ? 1 : 2;
            break;
        }
        break;
    }
    return true;
}
}
