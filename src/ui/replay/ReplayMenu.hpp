#pragma once

#include "FileList.hpp"
#include "ui/design/GuideOverlay.hpp"
#include "ui/menu/Menu.hpp"
#include "ui/menu/MenuCursor.hpp"
#include "ui/scene/Title.hpp"

#include <list>

namespace th105 {

class CMenuReplay : public Menu {
public:
    CMenuReplay();
    virtual ~CMenuReplay();
    virtual void unknown_menu_method();
    virtual bool update();
    virtual void render();

private:
    void refresh_file_list();
    bool update_delete_state();
    bool update_browse_state();
    bool update_mode_state();

    signed char state_04;
    signed char state_05;
    unsigned char reserved_06[2];
    CReplayList replay_list;
    TitleDesignResource design;
    ::CDesignObjectBase *items[3];
    MenuCursorState mode_cursor;
    MenuCursorState file_cursor;
    GuideOverlay guides[2];
    std::list<int> entries;
};

typedef char CMenuReplay_size_must_be_0x280[
    sizeof(CMenuReplay) == 0x280 ? 1 : -1];

} // namespace th105
