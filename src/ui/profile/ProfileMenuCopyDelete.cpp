#include "ProfileMenu.hpp"

extern "C" const char profile_copy_prompt_suffix[] = " \x82\xf0\x83\x52\x83\x73\x81\x5b\x82\xb5\x82\xdc\x82\xb7\x82\xa9\x81\x48";
extern "C" const char profile_delete_prompt_suffix[] = " \x82\xf0\x8d\xed\x8f\x9c\x82\xb5\x82\xdc\x82\xb7\x82\xa9\x81\x48";
extern template __declspec(noinline) std::string std::operator+(const std::string &, const char *);
extern template __declspec(noinline) std::string &std::string::assign(const std::string &, std::size_t, std::size_t);
extern template __declspec(noinline) std::string::~basic_string();

namespace th105 {

bool CProfileMenu::update_copy()
{
    switch (phase) {
    case PHASE_BEGIN:
        guides[GUIDE_PROFILE_LIST].visible = true;
        switch (select_profile(&selected_filename, &selected_stem)) {
        case MenuEditConfirmed:
            message_text.assign(
                std::operator+(
                    selected_stem,
                    profile_copy_prompt_suffix));
            show_profile_message(message_text.c_str(), 0);
            phase = PHASE_CONFIRM;
            return true;
        case MenuEditCancelled:
            operation = OP_ACTION_LIST;
            return true;
        }
        break;
    case PHASE_SUCCESS_NOTICE:
    case PHASE_FAILURE_NOTICE:
        guides[GUIDE_RESULT].visible = true;
        if (update_profile_confirmation() != 0)
            phase = PHASE_BEGIN;
        break;
    case PHASE_CONFIRM:
        guides[GUIDE_CONFIRM].visible = true;
        switch (update_profile_message()) {
        case MESSAGE_CANCELLED:
        case MESSAGE_SECOND_CHOICE:
            phase = PHASE_BEGIN;
            break;
        case MESSAGE_FIRST_CHOICE:
            phase = commit_copy() ? PHASE_SUCCESS_NOTICE : PHASE_FAILURE_NOTICE;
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
    switch (phase) {
    case PHASE_BEGIN:
        guides[GUIDE_PROFILE_LIST].visible = true;
        switch (select_profile(&selected_filename, &selected_stem)) {
        case MenuEditConfirmed:
            message_text.assign(
                std::operator+(
                    selected_stem,
                    profile_delete_prompt_suffix));
            show_profile_message(message_text.c_str(), 0);
            phase = PHASE_CONFIRM;
            return true;
        case MenuEditCancelled:
            operation = OP_ACTION_LIST;
            return true;
        }
        break;
    case PHASE_SUCCESS_NOTICE:
    case PHASE_FAILURE_NOTICE:
        guides[GUIDE_RESULT].visible = true;
        if (update_profile_confirmation() != 0)
            phase = PHASE_BEGIN;
        break;
    case PHASE_CONFIRM:
        guides[GUIDE_CONFIRM].visible = true;
        switch (update_profile_message()) {
        case MESSAGE_CANCELLED:
        case MESSAGE_SECOND_CHOICE:
            phase = PHASE_BEGIN;
            break;
        case MESSAGE_FIRST_CHOICE:
            phase = commit_delete() ? PHASE_SUCCESS_NOTICE : PHASE_FAILURE_NOTICE;
            break;
        default:
            return true;
        }
        break;
    }
    return true;
}

} // namespace th105
