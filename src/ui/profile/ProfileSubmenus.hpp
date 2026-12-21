#pragma once

#include "ui/menu/Menu.hpp"
#include "ui/menu/MenuCursor.hpp"
#include "ui/design/GuideOverlay.hpp"
#include "ui/scene/Title.hpp"
#include "ui/design/DesignBaseLifetime.hpp"
#include "ui/design/Tile.hpp"
#include "ui/design/UiPrimitives.hpp"

namespace th105 {

class CProfileCharacterSelect : public Menu {
public:
    explicit CProfileCharacterSelect(PlayerSlotRecord *player);
    virtual ~CProfileCharacterSelect();
    virtual bool update();
    virtual void render();

private:
    enum {
        COLUMN_CURSOR = 0,
        ROW_CURSOR = 1,
        ROSTER_COLUMNS = 2,
        FIRST_ROSTER_ANCHOR = 100,
        BACK_ANCHOR = 115,
        FULL_ROSTER_ANCHORS = 16, // Includes Back.
        LIMITED_ROSTER_CHARACTERS = 13,
        FULL_ROSTER_BACK_ROW = 8,
        LIMITED_ROSTER_BACK_ROW = 7,
        NO_CHARACTER = -1
    };

    void refresh_character_preview();
    DesignTextureHandle stand_texture;
    CSprite character_stand;
    PlayerSlotRecord *edited_profile; // Borrowed.
    int character_id;
    unsigned unknown_a4;
    CSprite reserved_sprite_a8;
    CDesignBase design;
    ::CDesignObjectBase *cell_anchors[17];
    MenuCursorState roster_cursors[2];
    GuideOverlay guide;
    int back_row;
};

class CProfileKeyConfig : public Menu {
public:
    CProfileKeyConfig(PlayerSlotRecord *player, int input_slot);
    virtual ~CProfileKeyConfig();
    virtual bool update();
    virtual void render();

private:
    enum {
        DIRECTION_ROWS = 4,
        CAPTURE_ROWS = 11,
        STORED_CODES = 12,
        CAPTURE_AXIS_CENTER_LIMIT = 500,
        SCAN_KANJI = 0x94
    };

    // Same byte layout as InputBindings. The editor indexes its rows in
    // display order and copies the last binding without editing it.
    struct BindingDraft {
        signed char source_id;
        int codes[STORED_CODES];
    };

    bool capture_binding(); // True while capture consumes the frame.
    PlayerSlotRecord *edited_profile; // Borrowed.
    CDesignBase design;
    DesignTextureHandle keyboard_labels;
    CTile keyboard_label_tile;
    DesignTextureHandle gamepad_labels;
    CTile gamepad_label_tile;
    ::CDesignObjectBase *objects[4];
    GuideOverlay guides[2];
    BindingDraft draft;
    unsigned char direct_combo_buttons;
    int next_binding_row;
    int held_input_ticks;
    int live_player_slot; // -1 skips live input rebinding.
};

typedef char CProfileCharacterSelect_size_must_be_0x288[
    sizeof(CProfileCharacterSelect) == 0x288 ? 1 : -1];
typedef char CProfileKeyConfig_size_must_be_0x330[
    sizeof(CProfileKeyConfig) == 0x330 ? 1 : -1];

} // namespace th105
