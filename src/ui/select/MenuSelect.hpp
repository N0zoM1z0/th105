#pragma once

#include "ui/design/GuideOverlay.hpp"
#include "ui/menu/Menu.hpp"
#include "ui/menu/MenuCursor.hpp"
#include "ui/profile/PlayerSlotRecord.hpp"
#include "ui/scene/Title.hpp"

#include <new>

namespace th105 {

class CMenuSelect : public Menu {
public:
    CMenuSelect();
    virtual ~CMenuSelect();

    virtual bool update();
    virtual void render();

private:
    bool update_primary_selection();
    bool update_player_assignment();

    signed char state_04;
    unsigned char reserved_05;
    unsigned char reserved_06[2];
    CDesignBase design;
    ::CDesignObjectBase *items[8];
    MenuCursorState cursor;
    signed char active_player;
    unsigned char reserved_71[3];
    GuideOverlay guides[2];
};

typedef char CMenuSelect_size_must_be_0x1c4[
    sizeof(CMenuSelect) == 0x1C4 ? 1 : -1];

} // namespace th105
