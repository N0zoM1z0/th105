#include "ProfileMenu.hpp"

extern "C" const char profile_copy_prompt_suffix[] = " \x82\xf0\x83\x52\x83\x73\x81\x5b\x82\xb5\x82\xdc\x82\xb7\x82\xa9\x81\x48";
extern "C" const char profile_delete_prompt_suffix[] = " \x82\xf0\x8d\xed\x8f\x9c\x82\xb5\x82\xdc\x82\xb7\x82\xa9\x81\x48";
extern template __declspec(noinline) std::string std::operator+(const std::string &, const char *);
extern template __declspec(noinline) std::string &std::string::assign(const std::string &, std::size_t, std::size_t);
extern template __declspec(noinline) std::string::~basic_string();

namespace th105 {

bool CProfileMenu::update_copy()
{
    switch (substate) {
    case 0:
        guides[4].visible = true;
        switch (select_profile(&string_518, &string_534)) {
        case 1:
            string_588.assign(
                std::operator+(
                    string_534,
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
        case MESSAGE_CANCELLED:
        case MESSAGE_SECOND_CHOICE:
            substate = 0;
            break;
        case MESSAGE_FIRST_CHOICE:
            substate = commit_copy() ? 1 : 2;
            break;
        default:
            return true;
        }
        break;
    }
    return true;
}

bool CProfileMenu::update_delete()
{
    switch (substate) {
    case 0:
        guides[4].visible = true;
        switch (select_profile(&string_518, &string_534)) {
        case 1:
            string_588.assign(
                std::operator+(
                    string_534,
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
        case MESSAGE_CANCELLED:
        case MESSAGE_SECOND_CHOICE:
            substate = 0;
            break;
        case MESSAGE_FIRST_CHOICE:
            substate = commit_delete() ? 1 : 2;
            break;
        default:
            return true;
        }
        break;
    }
    return true;
}

} // namespace th105
