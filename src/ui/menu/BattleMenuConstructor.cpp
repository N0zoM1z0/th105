// 0x00440B50: CMenuBattle's constructor.
#include "ui/menu/BattleMenu.hpp"
#include "ui/design/DesignObjects.hpp"
#include "ui/menu/MenuCursor.hpp"
#ifndef TH105_MENU_CURSOR_BINDINGS_ELSEWHERE
#include "ui/menu/MenuCursorBindings.cpp"
#endif
#include "ui/design/DesignBaseLifetime.hpp"
#include "battle/GameMode.hpp"
#include <stddef.h>
#include <vector>
#include "input/MenuInput.hpp"
#include "ui/menu/MenuSceneData.hpp"
namespace th105 {
CMenuBattle::CMenuBattle(CBattleManagerBase *owner) : battle(owner)
{
    typedef char PauseMenuLayout[offsetof(CMenuBattle, pause_state) == 0x04 &&
                                         offsetof(CMenuBattle, entry_rows) == 0x3C &&
                                         offsetof(CMenuBattle, entry_cursor) == 0x50 &&
                                         offsetof(CMenuBattle, menu_entries) == 0x64 &&
                                         offsetof(CMenuBattle, battle) == 0x74
                                     ? 1
                                     : -1];

    menu_entries.clear();
    if (get_game_mode() == GAME_MODE_STORY || get_game_mode() == GAME_MODE_ARCADE ||
        get_game_mode() == GAME_MODE_VS_COM) {
        design.load(battle_menu_story_path);
        menu_entries.push_back(RESUME_BATTLE);
        menu_entries.push_back(PLAYER_ONE_KEYS);
        menu_entries.push_back(EXIT_TO_SELECT);
        menu_entries.push_back(EXIT_TO_TITLE);
        for (unsigned i = 0; i < menu_entries.size(); ++i) {
            design.bind_object_alt(&entry_rows[i], 100 + 10 * i);
            entry_rows[i]->enabled = true;
        }
    } else if (get_game_mode() == GAME_MODE_SPELL_PRACTICE) {
        design.load(battle_menu_practice_path);
        menu_entries.push_back(RESUME_BATTLE);
        menu_entries.push_back(PLAYER_ONE_KEYS);
        menu_entries.push_back(EXIT_TO_TITLE);
        for (unsigned i = 0; i < menu_entries.size(); ++i) {
            design.bind_object_alt(&entry_rows[i], 100 + 10 * i);
            entry_rows[i]->enabled = true;
        }
    } else {
        design.load(battle_menu_normal_path);
        menu_entries.push_back(RESUME_BATTLE);
        menu_entries.push_back(PLAYER_ONE_KEYS);
        menu_entries.push_back(PLAYER_TWO_KEYS);
        menu_entries.push_back(EXIT_TO_SELECT);
        menu_entries.push_back(EXIT_TO_TITLE);
        for (unsigned i = 0; i < menu_entries.size(); ++i) {
            design.bind_object_alt(&entry_rows[i], 100 + 10 * i);
            entry_rows[i]->enabled = true;
        }
    }
    entry_cursor.bind_vertical(g_active_menu_input, menu_entries.size(), 0);
    pause_state = SELECT_ENTRY;
}
}
