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
    int message_result();
    int confirmation_result();

    signed char state_04;
    CDesignBase design;
    ::CDesignObjectBase *items[5];
    MenuCursorState cursor_50;
    std::vector<int> menu_entries;
    CBattleManagerBase *owner_74;
};

typedef char BattleMenuSize[sizeof(CMenuBattle) == 0x78 ? 1 : -1];

} // namespace th105
