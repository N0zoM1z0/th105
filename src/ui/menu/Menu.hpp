#pragma once

#include <string>
#include "engine/SceneIds.hpp"
#include "ui/menu/MenuSceneData.hpp"

namespace th105 {

// What the modal editors and pickers return each frame.
enum MenuEditResult {
    MenuEditPending = 0,
    MenuEditConfirmed = 1,
    MenuEditCancelled = 2,
};

struct PlayerSlotRecord;

class Menu {
public:
    Menu() { g_scene_mode = th105::SceneNoRequest; }
    virtual ~Menu() { g_scene_mode = th105::SceneNoRequest; }

    virtual void on_resume();
    virtual bool update() = 0;
    virtual void render() = 0;

protected:
    void initialize_profile_menu();
    void render_cursor(float x, float y, float scale);
    void render_profile_player_slot(
        PlayerSlotRecord *player, float x, float y);
    void render_profile_tiles();
    void render_profile_menu_footer();
    void show_profile_message(const char *message, bool alternate);
    enum MessageResponse {
        MESSAGE_PENDING = 0,
        MESSAGE_ACKNOWLEDGED = 1,
        MESSAGE_CANCELLED = 2,
        MESSAGE_FIRST_CHOICE = 3,
        MESSAGE_SECOND_CHOICE = 4
    };

    // Two-choice prompt (0x0043F6E0) and result notice (0x0043F870).
    int update_profile_message();
    int update_profile_confirmation();
    // 0x0043F8D0: hide the message box.
    void hide_profile_message();
    void show_profile_result(const char *message);
    int select_profile(std::string *selected, std::string *alternate);
};

typedef char Menu_size_must_be_0x04[sizeof(Menu) == 0x04 ? 1 : -1];

} // namespace th105
