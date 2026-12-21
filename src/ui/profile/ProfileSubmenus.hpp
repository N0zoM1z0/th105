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
    void refresh_character_preview();
    DesignTextureHandle texture;
    CSprite stand;
    PlayerSlotRecord *edited_profile; // Borrowed.
    int character;
    unsigned field_a4;
    CSprite portrait;
    CDesignBase design;
    ::CDesignObjectBase *items[17];
    MenuCursorState column;
    MenuCursorState row_1c8;
    GuideOverlay guide;
    int item_count;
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
