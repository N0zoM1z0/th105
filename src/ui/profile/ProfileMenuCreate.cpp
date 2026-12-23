#include "ProfileMenu.hpp"
#include "ui/profile/ProfileUiInfrastructure.hpp"
#include "ui/replay/FileList.hpp"
#include "ui/design/DesignObjects.hpp"
#include "audio/IndexedSoundEvents.hpp"
#include "ui/profile/PlayerSlotStorage.hpp"
#include "ui/profile/ProfileMenuCommit.hpp"
#include "ui/profile/ProfileMenuCreate.hpp"
extern "C" const char profile_copy_suffix[] =
    " \x82\xc9\x8f\xe3\x8f\x91\x82\xab\x82\xb5\x82\xdc\x82\xb7\x82\xa9\x81\x48";
extern template bool std::operator==(const std::string &, const char *);
extern template __declspec(noinline) std::string std::operator+(const std::string &, const char *);
extern template __declspec(noinline) std::string &std::string::assign(const std::string &,
                                                                      std::size_t, std::size_t);
extern template __declspec(noinline) std::string::~basic_string();
namespace th105 {
bool CProfileMenu::update_create()
{
    switch (phase) {
    case PHASE_BEGIN: {
        guides[GUIDE_EDIT_NAME].visible = true;
        signed char result = editor.update_selection();
        if (result > 0) {
            dispatch_indexed_event(SystemSoundConfirm);
            label->enabled = false;
            editor.read_profile_name(&entered_stem);
            if (!(entered_stem == profile_name_empty)) {
                requested_filename.assign(std::operator+(entered_stem, profile_file_extension));
                if (g_profile_ui_files.contains(&requested_filename)) {
                    message_text.assign(std::operator+(entered_stem, profile_copy_suffix));
                    show_profile_message(message_text.c_str(), 0);
                    phase = PHASE_CONFIRM;
                } else {
                    phase = commit_create() ? PHASE_SUCCESS_NOTICE : PHASE_FAILURE_NOTICE;
                }
            } else {
                operation = OP_ACTION_LIST;
                return true;
            }
        } else if (result < 0) {
            dispatch_indexed_event(SystemSoundCancel);
            label->enabled = false;
            operation = OP_ACTION_LIST;
            return true;
        }
        break;
    }
    case PHASE_SUCCESS_NOTICE:
    case PHASE_FAILURE_NOTICE:
        guides[GUIDE_RESULT].visible = true;
        if (update_profile_confirmation() != 0)
            operation = OP_ACTION_LIST;
        break;
    case PHASE_CONFIRM:
        guides[GUIDE_CONFIRM].visible = true;
        switch (update_profile_message()) {
        case MESSAGE_CANCELLED:
        case MESSAGE_SECOND_CHOICE:
            operation = OP_ACTION_LIST;
            break;
        case MESSAGE_FIRST_CHOICE:
            phase = commit_create() ? PHASE_SUCCESS_NOTICE : PHASE_FAILURE_NOTICE;
            break;
        }
        break;
    }
    return true;
}
}
