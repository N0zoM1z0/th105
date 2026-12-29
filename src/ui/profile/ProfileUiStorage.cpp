#include "ui/profile/ProfileUiInfrastructure.hpp"
#include "ui/profile/ProfileUiFont.hpp"
#include "ui/design/DesignBaseLifetime.hpp"
#include "ui/replay/FileList.hpp"
#include "assets/TextFontOwner.hpp"
#include "ui/profile/ProfileUiStorage.hpp"

extern "C" const char profile_menu_back_path[] = "data/menu/menuBack.dat";
extern "C" const char profile_menu_profile_path[] = "data/menu/menuProfile.dat";
extern "C" const char profile_menu_window_path[] = "data/menu/menuWindow.dat";
extern "C" const char profile_menu_profile_edit_path[] = "data/menu/menuProfileEdit.dat";
extern "C" const char profile_cursor_path[] = "data/menu/cursor.bmp";
extern "C" const char profile_list_seat_path[] = "data/menu/profile_list_seat.bmp";

namespace th105 {

extern const char profile_file_pattern[] = "profile/*.dat";

extern "C" {
TextFontOwner g_profile_ui_font;
}
CSprite g_menu_cursor_sprite;
CSprite g_profile_message_sprite;
CTile g_profile_tile;
CSprite g_profile_list_seat;
CProfileList g_profile_list;
CDesignBase g_profile_back_design;
CDesignBase g_profile_player_design;
CDesignBase g_profile_edit_design;
CDesignBase g_profile_window_design;

::CDesignObjectBase *g_profile_name_anchors[2];
::CDesignObjectBase *g_profile_edit_name_anchor;
::CDesignObjectBase *g_profile_message_main;
::CDesignObjectBase *g_profile_first_choice_selected;
::CDesignObjectBase *g_profile_second_choice_selected;
::CDesignObjectBase *g_profile_first_choice_idle;
::CDesignObjectBase *g_profile_second_choice_idle;
MenuCursorState g_profile_list_cursor;
MenuCursorState g_profile_message_cursor;
unsigned char g_show_session_names;
DesignTextureHandle g_profile_back_texture;
DesignTextureHandle g_profile_cursor_texture;
DesignTextureHandle g_profile_list_seat_texture;
DesignTextureHandle g_profile_message_texture;

} // namespace th105
