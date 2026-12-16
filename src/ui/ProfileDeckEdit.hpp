#pragma once

#include <deque>
#include <map>

#include "Menu.hpp"
#include "ui/CommonSpellResources.hpp"
#include "MenuCursor.hpp"
#include "GuideOverlay.hpp"
#include "Title.hpp"
#include "DesignBaseLifetime.hpp"
#include "Tile.hpp"
#include "../battle/EffectSprite.hpp"
#include "../battle/SpellData.hpp"

namespace th105 {

typedef std::map<short, signed char> ProfileDeckCountMap;
typedef std::deque<short> ProfileDeckKeyDeque;
typedef std::deque<SpellRecordMap::iterator> ProfileDeckIteratorDeque;

class CProfileDeckEdit : public Menu {
public:
    CProfileDeckEdit(PlayerSlotRecord *player, int character, CSprite *stand);
    virtual ~CProfileDeckEdit();
    virtual bool update();
    virtual void render();

    void import_deck_counts(const ProfileDeckKeyDeque &source);
    void export_deck_counts(ProfileDeckKeyDeque *destination);
    int available_count_for_index_448df0(int index);

private:
    void select_filter(signed char category);
    void show_record(SpellRecordView *record);

    PlayerSlotRecord *player_04;
    int character_08;
    CSprite *stand_0c;
    CDesignBase design_10;
    UiDesignObject *objects_44[20];
    DesignTextureHandle texture_94;
    CSprite sprite_98;
    unsigned field_12c;
    CSprite sprite_130;
    CSprite sprite_1c4;
    DesignTextureHandle texture_258;
    CTile tile_25c;
    DesignTextureHandle texture_300;
    CSprite sprite_304;
    ProfileDeckResourceGroupNative20 resources_398;
    SpellRecordMap *local_tree_3b8;
    SpellRecordMap *common_tree_3bc;
    ProfileDeckCountMap counts_3c0;
    ProfileDeckIteratorDeque filtered_3cc;
    char color_3e0;
    char total_3e1;
    MenuCursorState cursor_3e4;
    MenuCursorState cursor_3f8;
    unsigned char flags_40c[4];
    GuideOverlay guides_410[4];
};

typedef char CSprite_size_must_be_0x94[
    sizeof(CSprite) == 0x94 ? 1 : -1];
typedef char CTile_size_must_be_0xa4[
    sizeof(CTile) == 0xA4 ? 1 : -1];
typedef char CProfileDeckEdit_size_must_be_0x6b0[
    sizeof(CProfileDeckEdit) == 0x6B0 ? 1 : -1];

} // namespace th105
