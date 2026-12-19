#pragma once

#include "ui/design/Tile.hpp"
#include "ui/menu/MenuCursor.hpp"

class CDesignBase;
class CInputManager;

class CDesignObjectBase;

namespace th105 {

class CProfileList;

bool __cdecl initialize_profile_ui(CInputManager *input);
unsigned char __cdecl shutdown_profile_ui();
bool __cdecl render_profile_ui_frame();
void draw_profile_overlay(unsigned char alpha);

extern CProfileList g_profile_ui_files;

// Each native global has a CDesignBase constructor and registered cleanup.
extern CDesignBase g_profile_player_list;
extern CDesignBase g_profile_overlay_list;
extern CDesignBase g_profile_menu_background;
extern CDesignBase g_profile_footer_background;

extern CSprite g_profile_message_sprite;
extern CSprite g_profile_character_background;
extern CSprite g_menu_cursor_sprite;
extern CTile g_profile_tile;

extern ::CDesignObjectBase *g_profile_player_buttons[2];
extern ::CDesignObjectBase *g_profile_player_anchor;
extern ::CDesignObjectBase *g_profile_message_main;
extern ::CDesignObjectBase *g_profile_message_choice_a;
extern ::CDesignObjectBase *g_profile_message_choice_b;
extern ::CDesignObjectBase *g_profile_message_choice_c;
extern ::CDesignObjectBase *g_profile_message_choice_d;
extern MenuCursorState g_profile_global_cursor;
extern MenuCursorState g_profile_message_cursor;
extern unsigned char g_profile_network_pair;
extern DesignTextureHandle g_profile_back_texture;
extern DesignTextureHandle g_profile_cursor_texture;
extern DesignTextureHandle g_profile_list_seat_texture;
extern DesignTextureHandle g_profile_message_texture;

} // namespace th105
