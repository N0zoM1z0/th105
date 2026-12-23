#pragma once

#include "engine/CCriticalSection.hpp"
#include "input/InputManager.hpp"
#include <stddef.h>
#include <deque>
#include <string>
#include <vector>

class CFileReader;
class CFileWriter;

namespace th105 {

struct MatchSetup;

// One match of a replay: both sides' MatchSetup entries, the stage, music
// and seed, and the control words the match consumed frame by frame.
struct ReplayStorageSlot {
    signed char character_keys[2];
    unsigned char palettes[2];
    unsigned char fighter_categories[2];
    unsigned char player_indices[2];
    std::deque<short> decks[2];
    unsigned char combo_buttons[2];
    signed char difficulty;
    signed char stage;
    signed char bgm_id;
    unsigned int seed;
    std::deque<unsigned short> controls;

    ReplayStorageSlot &operator=(const ReplayStorageSlot &source);
    void write(CFileWriter *writer);
    bool read(CFileReader *reader);
    unsigned char is_drained();
    unsigned short pop_control_word(unsigned short *output);
    void clear_controls();
};

// The replay file's header: its game mode, the number of matches and which
// sides were played through a linked input.
struct ReplayHeader {
    unsigned char version_bytes[2];
    unsigned char month;
    unsigned char day;
    signed char game_mode;
    unsigned char unused_after_mode[2];
    signed char recorded_slot_count;
    signed char link_mask;
    unsigned char unused_tail;
};

// Records and plays the control words of both sides. The first two words
// are the managers of the linked inputs; playback injects into its own two
// input managers, which the match setup's links then point at.
struct ReplayStorage {
    CInputManagerEx *link_inputs[2];
    CInputManagerEx injected[2];
    PlayerInputLink links[2];
    ReplayHeader header;
    std::vector<ReplayStorageSlot> slots;
    ReplayStorageSlot *selected_slot; // Borrows an entry in slots.
    std::string filename;
    CCriticalSection control_queue_lock;
    signed char last_recorded_slot_index;
    signed char playback_slot_index;

    ReplayStorage();
    unsigned char playback_finished();
    unsigned short peek_control_word(unsigned short *output);
    void queue_control_word(unsigned short word);
    void publish_control_words();
    void collect_control_words();
    void copy_controls_to(std::deque<unsigned short> *destination);
    void reset_slots(signed char slot_count, signed char game_mode);
    // A replay file's format marker, -1 when it cannot be opened.
    int read_header_code(const char *path);
    bool load(const char *path);
    void save(const char *path);
    int build_filename(char *output, const char *player0_name, const char *player1_name);
    void expand_pattern(std::string *out, const char *key, const char *first, const char *second);
    void save_setup_slot(signed char slot, MatchSetup *setup);
    void load_setup_slot(signed char slot, MatchSetup *setup);
    void configure_watch_player(signed char slot, MatchSetup *setup);
    void configure_session_input(signed char character_key, int game_mode);
    void reset_locked();
};

extern ReplayStorage g_replay_storage;

typedef char ReplaySlotLayout[sizeof(ReplayStorageSlot) == 0x50 &&
                                      offsetof(ReplayStorageSlot, fighter_categories) == 0x04 &&
                                      offsetof(ReplayStorageSlot, decks) == 0x08 &&
                                      offsetof(ReplayStorageSlot, combo_buttons) == 0x30 &&
                                      offsetof(ReplayStorageSlot, bgm_id) == 0x34 &&
                                      offsetof(ReplayStorageSlot, controls) == 0x3c
                                  ? 1
                                  : -1];
typedef char ReplayStorageLayout
    [offsetof(ReplayStorage, injected) == 8 && offsetof(ReplayStorage, links) == 0xd8 &&
             offsetof(ReplayStorage, header) == 0xe8 && offsetof(ReplayStorage, slots) == 0xf4 &&
             offsetof(ReplayStorage, selected_slot) == 0x104 &&
             offsetof(ReplayStorage, filename) == 0x108 &&
             offsetof(ReplayStorage, control_queue_lock) == 0x124 &&
             offsetof(ReplayStorage, last_recorded_slot_index) == 0x140 &&
             offsetof(ReplayStorage, playback_slot_index) == 0x141
         ? 1
         : -1];
typedef char ReplayHeaderLayout
    [sizeof(ReplayHeader) == 10 && offsetof(ReplayHeader, recorded_slot_count) == 7 ? 1 : -1];

} // namespace th105
