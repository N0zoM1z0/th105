#pragma once

class CDesignObjectBase;
namespace th105 {
struct DesignTextureHandle;
}
extern "C" const char profile_cursor_path[];
extern "C" const char profile_list_seat_path[];
extern "C" const char profile_menu_back_path[];
extern "C" const char profile_menu_profile_edit_path[];
extern "C" const char profile_menu_profile_path[];
extern "C" const char profile_menu_window_path[];
namespace th105 {
extern DesignTextureHandle g_profile_back_texture;
extern ::CDesignObjectBase *g_profile_message_main;
extern const char profile_file_pattern[];
} // namespace th105
