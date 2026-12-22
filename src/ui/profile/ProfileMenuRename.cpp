#include "ProfileMenu.hpp"
#include "ui/profile/ProfileUiInfrastructure.hpp"
#include "ui/replay/FileList.hpp"
#include "ui/design/DesignObjects.hpp"
#include "audio/IndexedSoundEvents.hpp"
#include "ProfileMenuControllerRuntime.hpp"

#include <string.h>

extern "C" const char profile_name_empty[];
extern "C" const char profile_file_extension[];
extern "C" const char profile_copy_suffix[];

extern template bool std::operator==(const std::string &, const char *);
extern template __declspec(noinline) std::string std::operator+(const std::string &, const char *);
extern template __declspec(noinline) std::string &std::string::assign(const std::string &, std::size_t, std::size_t);
extern template __declspec(noinline) std::string::~basic_string();

namespace th105 {

bool CProfileMenu::update_rename()
{
    switch (phase) {
    case PHASE_BEGIN: {
        guides[GUIDE_PROFILE_LIST].visible = true;
        switch (select_profile(&selected_filename, &selected_stem)) {
        case MenuEditConfirmed:
            g_profile_menu_controller.set_editing(1);
            g_profile_menu_controller.set_edit_text(selected_stem.c_str());
            label->enabled = true;
            phase = PHASE_EDIT_RENAME;
            return true;
        case MenuEditCancelled:
            operation = OP_ACTION_LIST;
            return true;
        }
        break;
    }

    case PHASE_EDIT_RENAME: {
        guides[GUIDE_EDIT_NAME].visible = true;
        signed char result = editor.update_selection();
        if (result > 0) {
            dispatch_indexed_event(SystemSoundConfirm);
            label->enabled = false;
            editor.read_profile_name(&entered_stem);
            if (!(entered_stem == profile_name_empty)) {
            requested_filename.assign(
                std::operator+(
                    entered_stem,
                    profile_file_extension));

                if (_stricmp(requested_filename.c_str(), selected_filename.c_str()) != 0) {
                    if (g_profile_ui_files.contains(&requested_filename)) {
                        message_text.assign(
                            std::operator+(
                                entered_stem,
                                profile_copy_suffix));
                        show_profile_message(message_text.c_str(), 0);
                        phase = PHASE_CONFIRM;
                        return true;
                    }
                    goto commit_change;
                }
            }
        } else {
            if (result >= 0)
                break;
            dispatch_indexed_event(SystemSoundCancel);
            label->enabled = false;
        }
        phase = PHASE_BEGIN;
        break;
    }

    case PHASE_SUCCESS_NOTICE:
    case PHASE_FAILURE_NOTICE:
        guides[GUIDE_RESULT].visible = true;
        if (update_profile_confirmation() != 0)
            phase = PHASE_BEGIN;
        break;

    case PHASE_CONFIRM: {
        guides[GUIDE_CONFIRM].visible = true;
        switch (update_profile_message()) {
        case MESSAGE_CANCELLED:
        case MESSAGE_SECOND_CHOICE:
            phase = PHASE_BEGIN;
            break;
        case MESSAGE_FIRST_CHOICE:
            goto commit_change;
        default:
            return true;
        }
        break;
    }

    default:
        break;
    }
    return true;

commit_change:
    phase = commit_profile_change() ? PHASE_SUCCESS_NOTICE : PHASE_FAILURE_NOTICE;
    return true;
}

} // namespace th105
