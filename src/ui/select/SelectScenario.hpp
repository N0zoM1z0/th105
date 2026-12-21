#pragma once

#include "battle/GameMode.hpp"
#include "config/GameConfig.hpp"
#include "ui/design/GuideOverlay.hpp"
#include "ui/menu/MenuCursor.hpp"
#include "ui/scene/Title.hpp"
#include "ui/design/UiPrimitives.hpp"
#include "ui/design/Tile.hpp"
#include "input/InputManager.hpp"

#include <new>
#include <string>
#include <vector>

namespace th105 {

class CSelectScenario : public CSceneBase {
public:
    CSelectScenario();
    virtual ~CSelectScenario();
    virtual int update();
    virtual bool render();
    virtual void unknown_scene_method();
    virtual void on_scene_enter(int previous_scene);
    virtual void on_scene_exit(int next_scene);
    virtual int update_selection();

    void apply_scenario(int scenario_id);

private:
    MatchSetup *match_setup;
    CInputManager *scenario_input;
    std::string scenario_name;
    std::vector<int> scenario_ids;
    int scenario_count;
    DesignTextureHandle backdrop_texture;
    CSprite backdrop;
    DesignTextureHandle clear_badge_texture;
    CSprite clear_badge;
    DesignTextureHandle scenario_name_texture;
    CTile scenario_name_tiles;
    DesignTextureHandle stand_texture;
    CSprite stand_image;
    ::CDesignObjectBase *scenario_list_anchor;
    ::CDesignObjectBase *profile_info_anchor;
    CSprite *profile_name_sprite;
    MenuCursorState scenario_cursor;
    MenuCursorState difficulty_cursor;
    CDesignBase scenario_design;
    ::CDesignObjectBase *scenario_widgets[3];
    ::CDesignObjectBase *clear_badge_anchor;
    ::CDesignObjectBase *difficulty_indicators[4];
    unsigned int list_scroll_ticks;
    float list_row_offset;
    float list_scroll_start_offset;
    GuideOverlay guide;
};

typedef char CSelectScenario_size_must_be_0x3ec[
    sizeof(CSelectScenario) == 0x3EC ? 1 : -1];

} // namespace th105
