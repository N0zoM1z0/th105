#pragma once

#include "ui/replay/FileList.hpp"
#include "ui/design/GuideOverlay.hpp"
#include "Menu.hpp"
#include "MenuCursor.hpp"
#include "ui/select/SelectScenario.hpp"
#include "ui/scene/Title.hpp"
#include "ui/design/UiPrimitives.hpp"

namespace th105 {

class ResultList : public CFileList {
public:
    ResultList();
    virtual void populate();

    void set_player_character(int character) { player_character = character; }

private:
    friend class CMenuResult;

    enum { unseen_card = -1 };

    int player_character;
    // Populated alongside the inherited rows. Rendering and practice
    // selection do not read this second copy.
    std::deque<std::string> row_text_copies;
    std::deque<int> opponent_characters;
    std::deque<int> practice_difficulties;
    std::deque<short> practice_card_ids;
};

class CMenuResult : public Menu {
public:
    CMenuResult();
    virtual ~CMenuResult();
    // 1.06a shares CMenuReplay's slot +0x04 body at 0x00446F60.
    virtual void unknown_menu_method();
    virtual bool update();
    virtual void render();

private:
    void refresh_selected_character();
    bool update_active();

    DesignTextureHandle texture;
    CSprite character_sprite;
    std::vector<long> available_characters;
    int character_count;
    MenuCursorState character_cursor;
    int selected_character;
    ResultList results[15];
    bool initialized[15];
    unsigned char reserved_104f;
    CDesignBase design;
    ::CDesignObjectBase *selection;
    int reserved_1088;
    MenuCursorState result_cursor;
    GuideOverlay guide;
};

typedef char ResultList_size_must_be_0x108[
    sizeof(ResultList) == 0x108 ? 1 : -1];
typedef char CMenuResult_size_must_be_0x1148[
    sizeof(CMenuResult) == 0x1148 ? 1 : -1];

} // namespace th105
