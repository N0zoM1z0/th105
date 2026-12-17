#pragma once

#include "FileList.hpp"
#include "GuideOverlay.hpp"
#include "Menu.hpp"
#include "MenuCursor.hpp"
#include "SelectScenario.hpp"
#include "Title.hpp"
#include "UiPrimitives.hpp"

namespace th105 {

class ResultList : public CFileList {
public:
    ResultList();
    virtual void populate();

    void set_character_id(int character_id) { character_id_b4 = character_id; }

private:
    int character_id_b4;
    std::deque<std::string> indices_b8;
    std::deque<int> labels_cc;
    std::deque<int> values_e0;
    std::deque<short> metadata_f4;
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

    DesignTextureHandle texture_004;
    CSprite character_sprite_008;
    std::vector<long> available_characters_09c;
    int character_count_0ac;
    MenuCursorState character_cursor_0b0;
    int selected_character_0c4;
    ResultList results_0c8[15];
    bool initialized_1040[15];
    unsigned char reserved_104f;
    TitleDesignResource design_1050;
    UiDesignObject *selection_1084;
    int reserved_1088;
    MenuCursorState result_cursor_108c;
    GuideOverlay guide_10a0;
};

typedef char ResultList_size_must_be_0x108[
    sizeof(ResultList) == 0x108 ? 1 : -1];
typedef char CMenuResult_size_must_be_0x1148[
    sizeof(CMenuResult) == 0x1148 ? 1 : -1];

} // namespace th105
