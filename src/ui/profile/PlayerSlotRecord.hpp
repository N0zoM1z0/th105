#pragma once

#include "engine/Sprite.hpp"
#include "input/InputManager.hpp"
#include <deque>
#include <string>

namespace th105 {

struct PlayerSlotRecord {
    DesignTextureHandle name_texture;
    CSprite name_sprite;
    std::string profile_filename;
    std::string display_name;
    CInputManagerEx input;
    PlayerInputLink input_link;
    InputBindings primary;
    InputBindings secondary;
    unsigned char flag_1a8;
    unsigned char reserved_1a9[3];
    std::deque<short> decks_1ac[20];

    PlayerSlotRecord();
    void cleanup();
    void initialize_defaults();
    bool save_to_profile(const char *path);
    bool load_profile(const char *path);
    bool reload_profile();
    void set_name_color(unsigned char red, unsigned char green, unsigned char blue);
    void select_deck(signed char source);
    std::deque<short> *copy_deck(std::deque<short> *output, int index);
    std::deque<short> *load_default_deck(std::deque<short> *deck, int character);

private:
    void normalize_profile_name();
};

typedef PlayerSlotRecord ProfileMenuBaseData;

extern PlayerSlotRecord g_player_slot_records[2];

typedef char ProfileNameOffsets[
    offsetof(PlayerSlotRecord, name_texture) == 0x00 &&
    offsetof(PlayerSlotRecord, name_sprite) == 0x04 &&
    offsetof(PlayerSlotRecord, profile_filename) == 0x98 &&
    offsetof(PlayerSlotRecord, display_name) == 0xb4 ? 1 : -1];
typedef char ProfileInputOffset[offsetof(PlayerSlotRecord, input) == 0xd0 ? 1 : -1];
typedef char ProfileInputOwnerOffset[offsetof(PlayerSlotRecord, input_link) == 0x138 ? 1 : -1];
typedef char ProfilePrimaryOffset[offsetof(PlayerSlotRecord, primary) == 0x140 ? 1 : -1];
typedef char ProfileSecondaryOffset[offsetof(PlayerSlotRecord, secondary) == 0x174 ? 1 : -1];
typedef char ProfileDeckOffset[offsetof(PlayerSlotRecord, decks_1ac) == 0x1ac ? 1 : -1];
typedef char PlayerSlotRecordSize[sizeof(PlayerSlotRecord) == 0x33c ? 1 : -1];

} // namespace th105
