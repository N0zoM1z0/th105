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

    enum View {
        CHOOSE_ACTION = 0,
        BROWSE_REPLAYS = 1,
        DELETE_REPLAYS = 2
    };

    enum DeletePhase {
        SELECT_FILE_TO_DELETE = 0,
        CONFIRM_DELETE = 1,
        SHOW_DELETE_RESULT = 2
    };

    enum Action {
        PLAY_REPLAY = 0,
        REMOVE_REPLAY = 1,
        LEAVE_MENU = 2,
        ACTION_COUNT = 3
    };

    enum Guide {
        ACTION_GUIDE = 0,
        BROWSE_GUIDE = 1,
        GUIDE_COUNT = 2
    };

    signed char view;
    signed char delete_phase;
    unsigned char reserved_06[2];
    CReplayList replay_list;
    CDesignBase design;
    ::CDesignObjectBase *action_rows[ACTION_COUNT];
    MenuCursorState action_cursor;
    MenuCursorState file_cursor;
    GuideOverlay guides[GUIDE_COUNT];
    std::list<int> parent_row_indices;
};

typedef char CMenuReplay_size_must_be_0x280[
    sizeof(CMenuReplay) == 0x280 ? 1 : -1];

} // namespace th105
