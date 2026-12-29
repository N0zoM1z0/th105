#pragma once

#include "ui/design/DesignBaseLifetime.hpp"
#include "Menu.hpp"
#include "MenuCursor.hpp"

namespace th105 {

struct CBattleManagerBase;

class CMenuBattle : public Menu {
public:
    explicit CMenuBattle(CBattleManagerBase *owner);
    virtual ~CMenuBattle();
    virtual bool update();
    virtual void render();

private:
    enum Entry {
        RESUME_BATTLE = 0,
        PLAYER_ONE_KEYS = 1,
        PLAYER_TWO_KEYS = 2,
        EXIT_TO_SELECT = 3,
        EXIT_TO_TITLE = 4
    };

    enum PauseState {
        SELECT_ENTRY = 0,
        SAVE_PROMPT_STRIDE = 10,
        ASK_SAVE_BEFORE_SELECT = EXIT_TO_SELECT * SAVE_PROMPT_STRIDE,
        ASK_SAVE_BEFORE_TITLE = EXIT_TO_TITLE * SAVE_PROMPT_STRIDE,
        SAVED_BEFORE_SELECT = ASK_SAVE_BEFORE_SELECT + 1,
        SAVED_BEFORE_TITLE = ASK_SAVE_BEFORE_TITLE + 1
    };

    signed char pause_state;
    CDesignBase design;
    ::CDesignObjectBase *entry_rows[5];
    MenuCursorState entry_cursor;
    std::vector<int> menu_entries;
    CBattleManagerBase *battle;
};

typedef char BattleMenuSize[sizeof(CMenuBattle) == 0x78 ? 1 : -1];

} // namespace th105
