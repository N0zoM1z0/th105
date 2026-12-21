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
    bool capture_key_input();
    PlayerSlotRecord *edited_profile; // Borrowed.
    CDesignBase design;
    DesignTextureHandle texture_3c;
    CTile tile_40;
    DesignTextureHandle texture_e4;
    CTile tile_e8;
    ::CDesignObjectBase *objects[4];
    GuideOverlay guides[2];
    signed char character;
    int keys[11];
    int field_31c;
    unsigned char alternate;
    int count_324;
    int state_328;
    int live_player_slot; // -1 skips live input rebinding.
};

typedef char CProfileCharacterSelect_size_must_be_0x288[
    sizeof(CProfileCharacterSelect) == 0x288 ? 1 : -1];
typedef char CProfileKeyConfig_size_must_be_0x330[
    sizeof(CProfileKeyConfig) == 0x330 ? 1 : -1];

} // namespace th105
