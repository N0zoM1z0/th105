#pragma once

#include "engine/Sprite.hpp"
#include "input/InputManager.hpp"
#include <deque>
#include <string>

namespace th105 {

struct PlayerSlotRecord {
    DesignTextureHandle texture_000;
    CSprite sprite_004;
    std::string string_098;
    std::string string_0b4;
    CInputManagerEx input_0d0;
    CInputManagerEx *input_owner_138;
    unsigned char flag_13c;
    unsigned char reserved_13d[3];
    InputBindings primary;
    InputBindings secondary;
    unsigned char flag_1a8;
    unsigned char reserved_1a9[3];
    std::deque<unsigned short> decks_1ac[20];

    PlayerSlotRecord();
    void cleanup();
    void initialize_defaults();
    bool save_to_profile(const char *path);
    bool load_profile(const char *path);
    bool reload_profile();
    void set_profile_color(unsigned char red, unsigned char green, unsigned char blue);
    void select_deck(signed char source);
    std::deque<unsigned short> *copy_deck(std::deque<unsigned short> *output, int index);
    std::deque<unsigned short> *load_default_deck(std::deque<unsigned short> *deck, int character);

private:
    void normalize_profile_name();
};

typedef PlayerSlotRecord ProfileMenuBaseData;

extern PlayerSlotRecord g_player_slot_records[2];

typedef char ProfileInputOffset[offsetof(PlayerSlotRecord, input_0d0) == 0xd0 ? 1 : -1];
typedef char ProfileInputOwnerOffset[offsetof(PlayerSlotRecord, input_owner_138) == 0x138 ? 1 : -1];
typedef char ProfilePrimaryOffset[offsetof(PlayerSlotRecord, primary) == 0x140 ? 1 : -1];
typedef char ProfileSecondaryOffset[offsetof(PlayerSlotRecord, secondary) == 0x174 ? 1 : -1];
typedef char ProfileDeckOffset[offsetof(PlayerSlotRecord, decks_1ac) == 0x1ac ? 1 : -1];
typedef char PlayerSlotRecordSize[sizeof(PlayerSlotRecord) == 0x33c ? 1 : -1];

} // namespace th105
