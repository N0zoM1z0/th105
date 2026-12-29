#pragma once

#include "ui/design/Tile.hpp"
#include "ui/menu/MenuCursor.hpp"
#include "ui/profile/ProfileUiInit.hpp"
#include "ui/profile/ProfileUiLifecycle.hpp"
#include "ui/profile/ProfileUiStorage.hpp"

class CDesignBase;
class CInputManager;

class CDesignObjectBase;

namespace th105 {

class CProfileList;

extern CProfileList g_profile_list;

// Each global is a CDesignBase with a registered destructor.
extern CDesignBase g_profile_edit_design;
extern CDesignBase g_profile_back_design;
extern CDesignBase g_profile_player_design;
extern CDesignBase g_profile_window_design;

extern CSprite g_profile_message_sprite;
extern CSprite g_profile_list_seat;
extern CSprite g_menu_cursor_sprite;
extern CTile g_profile_tile;

extern ::CDesignObjectBase *g_profile_name_anchors[2];
extern ::CDesignObjectBase *g_profile_edit_name_anchor;
extern ::CDesignObjectBase *g_profile_first_choice_selected;
extern ::CDesignObjectBase *g_profile_second_choice_selected;
extern ::CDesignObjectBase *g_profile_first_choice_idle;
extern ::CDesignObjectBase *g_profile_second_choice_idle;
extern MenuCursorState g_profile_list_cursor;
extern MenuCursorState g_profile_message_cursor;
extern unsigned char g_show_session_names;
extern DesignTextureHandle g_profile_cursor_texture;
extern DesignTextureHandle g_profile_list_seat_texture;
extern DesignTextureHandle g_profile_message_texture;

} // namespace th105
