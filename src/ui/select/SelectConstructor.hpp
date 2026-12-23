#pragma once
#include "engine/SceneBase.hpp"
#include "ui/scene/Title.hpp"
#include "ui/menu/MenuCursor.hpp"
#include "input/InputCluster.hpp"
#include "ui/design/Tile.hpp"
#include "ui/design/GuideOverlay.hpp"
#include "ui/design/DesignBaseLifetime.hpp"
#include "battle/animation/EffectSprite.hpp"
#include "battle/effects/EffectManager.hpp"
#include <string>
#include <deque>
#include <vector>
#include <stddef.h>
#include "battle/GameMode.hpp"
namespace th105 {
extern "C" const int select_stage_ids[], select_default_bgm_ids[], select_alternate_bgm_ids[];
extern "C" const char select_ctor_bg[], select_ctor_names[], select_ctor_rnd_names[],
    select_ctor_character_design[];
extern "C" const char select_ctor_cursor_format[], select_ctor_back1[], select_ctor_back2[],
    select_ctor_bg_design[];
extern "C" const char select_ctor_bg_picture_format[], select_ctor_bg_name_format[],
    select_ctor_music[];
extern "C" const char select_ctor_palette_format[], select_ctor_stand_format[];
struct CNetworkBase;
struct SelectCursor2D {
    MenuCursorState horizontal;
    MenuCursorState vertical;

    unsigned char update()
    {
        return static_cast<unsigned char>(horizontal.update() | (vertical.update() << 1));
    }

    void advance()
    {
        horizontal.update();
        vertical.update();
    }
};

typedef char SelectCursor2DLayout
    [offsetof(SelectCursor2D, vertical) == 0x14 && sizeof(SelectCursor2D) == 0x28 ? 1 : -1];

class CSelect : public CSceneBase {
public:
    CSelect();
    virtual ~CSelect();
    void bind_character(int side, int character);
    virtual int update();
    virtual bool render();
    virtual void on_scene_enter(int);
    virtual void on_scene_exit(int);
    virtual int update_selection();
    int update_characters();
    int update_stage();
    // The scene factory allocates 0x2ED8 bytes; unnamed ranges are never initialized.
    enum SelectionPage { SELECT_CHARACTERS = 0, SELECT_STAGE = 1 };
    enum {
        ALTERNATE_BGM_CONTROL = 2,
        RANDOM_STAGE_ROW = 0,
        RANDOM_CHARACTER_ID = 15,
        BASE_ROSTER_SIZE = 13,
        FULL_ROSTER_SIZE = 15
    };

    int selection_page;
    MatchSetup *setup;
    CInputManager *inputs[2];
    CInputManagerCluster stage_input;
    bool show_character_panel[2];
    bool retry_second_input_binding;
    bool bonus_characters_locked;
    int stage_choice_count;
    std::vector<int> stage_ids, default_bgm_ids, alternate_bgm_ids;
    std::string strings[2];
    SelectCursor2D character_cursors[2];
    CDesignBase character_design;
    DesignTextureHandle cursor_textures[2];
    ::CSprite cursor_images[2];
    DesignTextureHandle character_backdrop_texture;
    ::CSprite character_backdrop;
    DesignTextureHandle character_name_texture;
    ::CTile character_name_tiles;
    DesignTextureHandle random_name_texture;
    ::CSprite random_name_image;
    DesignTextureHandle portrait_textures[2];
    ::CSprite portrait_images[2];
    ::CDesignObjectBase *character_cell_anchors[16];
    ::CDesignObjectBase *character_name_anchors[2];
    ::CDesignObjectBase *player_info_anchors[2];
    int auxiliary_title_handle;
    CSprite *player_name_sprites[2];
    ::CDesignObjectBase *scrolling_backdrop_anchor;
    DesignTextureHandle back_textures[2];
    CSpriteEx back_images[2];
    int backdrop_scroll_phase;
    unsigned char character_confirmed[2];
    CEffectManager<CSelectObject> effects[15][2];
    // The effects of each side's chosen character; null for random.
    CEffectManager<CSelectObject> *selected_effects[2];
    MenuCursorState stage_cursor, bgm_cursor;
    CDesignBase stage_design;
    DesignTextureHandle stage_preview_textures[16], stage_name_textures[16];
    ::CSprite stage_preview_images[16], stage_name_images[16];
    ::CDesignObjectBase *stage_controls[3];
    ::CDesignObjectBase *stage_preview_anchor, *stage_name_anchor;
    DesignTextureHandle bgm_label_texture;
    ::CTile bgm_labels;
    ::CDesignObjectBase *bgm_label_anchor;
    unsigned char stage_panel_alpha;
    int stage_scroll_ticks;
    float stage_row_offset, stage_scroll_start_offset;
    GuideOverlay guides[2];
};
#define CHECK_FIELD(n, o) typedef char SelectLayout_##n[(offsetof(CSelect, n) == o) ? 1 : -1]
CHECK_FIELD(stage_input, 0x18);
CHECK_FIELD(stage_ids, 0x98);
CHECK_FIELD(default_bgm_ids, 0xa8);
CHECK_FIELD(alternate_bgm_ids, 0xb8);
CHECK_FIELD(show_character_panel, 0x90);
CHECK_FIELD(retry_second_input_binding, 0x92);
CHECK_FIELD(bonus_characters_locked, 0x93);
CHECK_FIELD(character_cursors, 0x100);
CHECK_FIELD(character_confirmed, 0x7f8);
CHECK_FIELD(selected_effects, 0x1954);
CHECK_FIELD(stage_cursor, 0x195c);
CHECK_FIELD(bgm_cursor, 0x1970);
CHECK_FIELD(stage_panel_alpha, 0x2d78);
CHECK_FIELD(stage_scroll_ticks, 0x2d7c);
CHECK_FIELD(stage_row_offset, 0x2d80);
CHECK_FIELD(stage_scroll_start_offset, 0x2d84);
CHECK_FIELD(strings, 0xc8);
CHECK_FIELD(character_design, 0x150);
CHECK_FIELD(cursor_images, 0x18c);
CHECK_FIELD(character_backdrop, 0x2b8);
CHECK_FIELD(character_name_tiles, 0x350);
CHECK_FIELD(random_name_image, 0x3f8);
CHECK_FIELD(portrait_images, 0x494);
CHECK_FIELD(character_cell_anchors, 0x5bc);
CHECK_FIELD(back_images, 0x624);
CHECK_FIELD(effects, 0x7fc);
CHECK_FIELD(stage_design, 0x1984);
CHECK_FIELD(stage_preview_textures, 0x19b8);
CHECK_FIELD(stage_name_textures, 0x19f8);
CHECK_FIELD(stage_preview_images, 0x1a38);
CHECK_FIELD(stage_name_images, 0x2378);
CHECK_FIELD(bgm_labels, 0x2cd0);
CHECK_FIELD(guides, 0x2d88);
typedef char SelectCompleteStorage[(sizeof(CSelect) == 0x2ed8) ? 1 : -1];
#undef CHECK_FIELD
}

typedef char CSelect_state_offset[offsetof(th105::CSelect, selection_page) == 8 ? 1 : -1];
typedef char CSelect_setup_offset[offsetof(th105::CSelect, setup) == 0xc ? 1 : -1];
typedef char CSelect_inputs_offset[offsetof(th105::CSelect, inputs) == 0x10 ? 1 : -1];
