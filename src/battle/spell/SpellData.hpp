#pragma once
#include "engine/TextureHandleValue.hpp"

#include <deque>
#include <map>

#include <string>
#include "battle/spell/CommonSpellStorage.hpp"

namespace th105 {

struct SpellRecordCopyShort {
    short value;

    SpellRecordCopyShort() {}
    SpellRecordCopyShort(short source) : value(source) {}
    SpellRecordCopyShort(const SpellRecordCopyShort &source) : value(source.value)
    {
        // The record's special member loads and stores this a second time.
        value = source.value;
    }
    SpellRecordCopyShort &operator=(short source)
    {
        value = source;
        return *this;
    }
    operator short() const { return value; }
};

// Discriminants used by the spell CSV consumers, not deck filter page IDs.
enum SpellRecordKind {
    SPELL_RECORD_MAX_HEALTH = -1,
    SPELL_RECORD_SKILL_CARD = 1,
    SPELL_RECORD_SPELL_CARD = 2
};

enum SpellNameAtlasGeometry { SPELL_NAME_ROW_HEIGHT = 16, SPELL_NAMES_PER_ATLAS = 16 };

struct SpellCardRecord {
    std::string name;
    signed char kind;
    // The CSV word supplies the skill group, spell cost, or story health.
    SpellRecordCopyShort kind_payload;
    std::string description;
    SpellRecordCopyShort story_time_limit_frames;
    short reward_tier;
    // The owner's texture deque keeps the atlas alive; this row borrows it.
    DesignTextureHandle name_atlas_texture;
    DesignTextureHandle card_texture_handle;
    int name_atlas_y;

    SpellCardRecord() {}
};

typedef char
    SpellCardRecordOffsets[offsetof(SpellCardRecord, name) == 0x00 &&
                                   offsetof(SpellCardRecord, kind) == 0x1c &&
                                   offsetof(SpellCardRecord, kind_payload) == 0x1e &&
                                   offsetof(SpellCardRecord, story_time_limit_frames) == 0x3c &&
                                   offsetof(SpellCardRecord, reward_tier) == 0x3e &&
                                   offsetof(SpellCardRecord, name_atlas_texture) == 0x40 &&
                                   offsetof(SpellCardRecord, name_atlas_y) == 0x48
                               ? 1
                               : -1];
typedef char SpellCardRecord_size_must_be_0x4c[sizeof(SpellCardRecord) == 0x4c ? 1 : -1];

// The layout of a VC8 std::deque<short>, for the two places that reproduce
// inlined code by reading its length.
struct ShortDequeLayout {
    unsigned allocator;
    short **blocks;
    unsigned block_capacity;
    unsigned first_offset;
    unsigned live_count;
};

typedef char ShortDequeSize[sizeof(std::deque<short>) == 0x14 ? 1 : -1];

typedef std::deque<unsigned> SpellTextureHandles;
typedef std::map<int, SpellCardRecord> SpellRecordMap;

// The parser never reads the receiver. The checked deque/map are passed
// explicitly so the same parser can build per-character and common cards.
struct SpellCardCsvLoader {
    void parse_spell_csv_and_build_card_resources(const char *character_name, const char *path,
                                                  SpellTextureHandles *image_owner,
                                                  SpellRecordMap *destination);
};

// Each loaded record borrows its textures from this resource owner.
struct SpellCardResources : SpellCardCsvLoader {
    SpellTextureHandles owned_textures;
    SpellRecordMap local_records;

    SpellCardResources();
    ~SpellCardResources();
    void clear_spell_entries();
    SpellCardRecord *find_local_then_common_spell_record(int key);
    unsigned char load_character_card_resources(int character_key, signed char story_mode,
                                                unsigned char load_textures);
};

typedef char SpellResourceGroupSize[sizeof(SpellCardResources) == 0x20 ? 1 : -1];
typedef char SpellResourceGroupMap[offsetof(SpellCardResources, local_records) == 0x14 ? 1 : -1];

// A fighter's starting card IDs, remaining draw queue, and the selected
// card ID for each skill group. Character owns one at +0x4F0.
struct SpellDeck : SpellCardResources {
    std::deque<short> starting_card_ids;
    std::deque<short> draw_queue;
    unsigned char selected_skill_card_ids[0x20];

    ~SpellDeck() { clear_resources(); }
    void initialize_side_deck(const std::deque<short> *cards);
    void clear_resources();

    void parse_spell_csv(const char *character_name, const char *path,
                         SpellTextureHandles *image_owner, SpellRecordMap *records,
                         std::deque<short> *selected_spell_ids);
    void finalize_loaded_spell_data();
    void shuffle_draw_queue();
    void reset_draw_queue(unsigned char shuffle);
    short draw_next_card_id(); // -1 when the queue is empty.
    unsigned char load_spell_data(int character_key, signed char story_mode,
                                  unsigned char alternate_loader);
    unsigned char load_spell_csv(int character_key, signed char story_mode,
                                 std::deque<short> *selected_spell_ids);
};

typedef char SpellDataOwnerIds[offsetof(SpellDeck, starting_card_ids) == 0x20 &&
                                       offsetof(SpellDeck, draw_queue) == 0x34 &&
                                       offsetof(SpellDeck, selected_skill_card_ids) == 0x48
                                   ? 1
                                   : -1];
typedef char SpellDataOwnerSize[sizeof(SpellDeck) == 0x68 ? 1 : -1];

extern SpellRecordMap g_common_spell_tree;
extern SpellTextureHandles g_common_spell_image_handles;

// Both CSV loaders write these dimensions when they load a card image.
extern unsigned g_spell_card_image_width;
extern unsigned g_spell_card_image_height;
struct TextFontOwner;

extern TextFontOwner g_spell_name_atlas_font;

} // namespace th105
