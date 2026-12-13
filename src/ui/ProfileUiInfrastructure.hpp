#pragma once

#include "Tile.hpp"

class CDesignBase;

namespace th105 {

struct UiDesignObject;

// Each native global has a CDesignBase constructor and registered cleanup.
extern CDesignBase g_profile_player_list;
extern CDesignBase g_profile_overlay_list;
extern CDesignBase g_profile_menu_background;
extern CDesignBase g_profile_footer_background;

extern CSprite g_profile_message_sprite;
extern CSprite g_profile_character_background;
extern CSprite g_menu_cursor_sprite;
extern CTile g_profile_tile;

} // namespace th105
