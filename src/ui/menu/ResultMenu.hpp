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

    void set_character_id(int character_id) { character_id_b4 = character_id; }

private:
    friend class CMenuResult;

    int character_id_b4;
    std::deque<std::string> indices;
    // Per row: the spell card's character, the difficulty it was met on and
    // the card itself (-1 for a card not yet seen).
    std::deque<int> characters;
    std::deque<int> difficulties;
    std::deque<short> spell_cards;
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
