#pragma once

#include "DesignBaseLifetime.hpp"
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
    int message_result();
    int confirmation_result();

    signed char state_04;
    CDesignBase design_08;
    UiDesignObject *items_3c[5];
    MenuCursorState cursor_50;
    std::vector<int> menu_entries_64;
    CBattleManagerBase *owner_74;
};

typedef char BattleMenuSize[sizeof(CMenuBattle) == 0x78 ? 1 : -1];

} // namespace th105
