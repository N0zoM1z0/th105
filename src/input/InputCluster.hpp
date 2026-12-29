#pragma once

#include "InputManager.hpp"

#include <deque>
#include <vector>

class CInputManagerCluster : public CInputManager {
public:
    std::deque<CInputManager *> sources; // Borrows keyboard and gamepad managers.
    // Last source to replace any merged counter; unchanged when none does.
    signed char contributing_source_id;

    signed char get_active_source() const;
    virtual void update_player_input_counters_from_raw();
};

typedef char CInputManagerCluster_layout[sizeof(CInputManagerCluster) == 0x78 &&
                                                 offsetof(CInputManagerCluster, sources) == 0x60 &&
                                                 offsetof(CInputManagerCluster,
                                                          contributing_source_id) == 0x74
                                             ? 1
                                             : -1];

namespace th105 {

using ::CInputManagerCluster;

struct InputStateTableStorage {
    int key_counters[256];
    std::vector<unsigned char> tracked_keys;
    unsigned char shift_down;
    unsigned char alt_down;
    unsigned char control_down;

    InputStateTableStorage();
    void reset_input_state_table();
    void update_input_state_table();
    void add_tracked_key(unsigned char key);
    void set_input_state_table_entry(unsigned char key, bool state);
    bool is_initial_press(unsigned char key, bool require_shift, bool require_alt,
                          bool require_control) const;
};

typedef char
    InputStateTableStorage_layout[offsetof(InputStateTableStorage, tracked_keys) == 0x400 &&
                                          offsetof(InputStateTableStorage, shift_down) == 0x410 &&
                                          offsetof(InputStateTableStorage, alt_down) == 0x411 &&
                                          offsetof(InputStateTableStorage, control_down) == 0x412
                                      ? 1
                                      : -1];

} // namespace th105
