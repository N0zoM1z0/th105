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
    enum FilterPage {
        FILTER_ALL_CARDS = 0,
        FILTER_SYSTEM_CARDS = 1,
        FILTER_SKILL_CARDS = 2,
        FILTER_SPELL_CARDS = 3,
        FILTER_DECK_CONTENTS = 4,
        FILTER_PAGE_COUNT = 5
    };
    enum { FIRST_FILTER_MARK_SLOT = 7 };

    void select_filter(signed char page);
    void show_record(SpellCardRecord *record);

    PlayerSlotRecord *edited_profile; // Borrowed.
    int character_08;
    CSprite *character_stand; // Borrowed from the character selector.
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
    SpellCardResources resources;
    SpellRecordMap *local_tree;
    SpellRecordMap *common_tree;
    ProfileDeckCountMap counts;
    ProfileDeckIteratorDeque filtered;
    char displayed_card_cost;
    char total;
    MenuCursorState card_list_cursor;
    MenuCursorState filter_cursor;
    signed char filter_page;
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
    typedef char FilterOffsets[
        offsetof(CProfileDeckEdit, displayed_card_cost) == 0x3e0 &&
        offsetof(CProfileDeckEdit, card_list_cursor) == 0x3e4 &&
        offsetof(CProfileDeckEdit, filter_cursor) == 0x3f8 &&
        offsetof(CProfileDeckEdit, filter_page) == 0x40c ? 1 : -1];
};

typedef char CSprite_size_must_be_0x94[
    sizeof(CSprite) == 0x94 ? 1 : -1];
typedef char CTile_size_must_be_0xa4[
    sizeof(CTile) == 0xA4 ? 1 : -1];
typedef char CProfileDeckEdit_size_must_be_0x6b0[
    sizeof(CProfileDeckEdit) == 0x6B0 ? 1 : -1];

} // namespace th105
