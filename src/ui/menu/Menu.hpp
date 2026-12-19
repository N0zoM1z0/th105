#pragma once

#include <string>

extern "C" int g_scene_mode;

namespace th105 {

struct PlayerSlotRecord;

class Menu {
public:
    Menu() { g_scene_mode = 22; }
    virtual ~Menu() { g_scene_mode = 22; }

    virtual void unknown_menu_method();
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
    // The shared message box's choice (0 none yet, 1 or 2) and confirmation
    // (0x0043F6E0, 0x0043F870); neither reads the menu.
    int update_profile_message();
    int update_profile_confirmation();
    // 0x0043F8D0: hide the message box.
    void hide_profile_message();
    void show_profile_result(const char *message);
    int select_profile(std::string *selected, std::string *alternate);
};

typedef char Menu_size_must_be_0x04[sizeof(Menu) == 0x04 ? 1 : -1];

} // namespace th105
