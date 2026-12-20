#pragma once

#include <deque>
#include <map>

#include "ui/menu/Menu.hpp"
#include "ui/CommonSpellResources.hpp"
#include "ui/menu/MenuCursor.hpp"
#include "ui/design/GuideOverlay.hpp"
#include "ui/scene/Title.hpp"
#include "ui/design/DesignBaseLifetime.hpp"
#include "ui/design/Tile.hpp"
#include "battle/animation/EffectSprite.hpp"
#include "battle/spell/SpellData.hpp"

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
    int available_count_for_index(int index);

private:
    void select_filter(signed char category);
    void show_record(SpellCardRecord *record);

    PlayerSlotRecord *player_04;
    int character_08;
    CSprite *stand_0c;
    CDesignBase design;
    ::CDesignObjectBase *objects[20];
    DesignTextureHandle description_texture;
    CSprite description_sprite;
    unsigned field_12c;
    CSprite sprite_130;
    CSprite card_art_sprite;
    DesignTextureHandle digit_atlas_texture;
    CTile card_count_digits;
    DesignTextureHandle character_name_texture;
    CSprite character_name_sprite;
    ProfileDeckResourceGroupNative20 resources;
    SpellRecordMap *local_tree;
    SpellRecordMap *common_tree;
    ProfileDeckCountMap counts;
    ProfileDeckIteratorDeque filtered;
    char color;
    char total;
    MenuCursorState cursor_3e4;
    MenuCursorState cursor_3f8;
    signed char category;
    // The result box, the save prompt, and a card picked up to change its count.
    unsigned char result_open;
    unsigned char save_prompt_open;
    unsigned char card_held;
    GuideOverlay guides[4];

    struct Layout;
};

struct CProfileDeckEdit::Layout {
    typedef char PresentationOffsets[
        offsetof(CProfileDeckEdit, description_texture) == 0x094 &&
        offsetof(CProfileDeckEdit, description_sprite) == 0x098 &&
        offsetof(CProfileDeckEdit, card_art_sprite) == 0x1c4 &&
        offsetof(CProfileDeckEdit, digit_atlas_texture) == 0x258 &&
        offsetof(CProfileDeckEdit, card_count_digits) == 0x25c &&
        offsetof(CProfileDeckEdit, character_name_texture) == 0x300 &&
        offsetof(CProfileDeckEdit, character_name_sprite) == 0x304 ? 1 : -1];
};

typedef char CSprite_size_must_be_0x94[
    sizeof(CSprite) == 0x94 ? 1 : -1];
typedef char CTile_size_must_be_0xa4[
    sizeof(CTile) == 0xA4 ? 1 : -1];
typedef char CProfileDeckEdit_size_must_be_0x6b0[
    sizeof(CProfileDeckEdit) == 0x6B0 ? 1 : -1];

} // namespace th105
