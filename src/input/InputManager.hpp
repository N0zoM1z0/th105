#pragma once

#include <stddef.h>
#include <vector>

namespace th105 {

enum InputButtonIndex {
    InputButtonA = 0,
    InputButtonB = 1,
    InputButtonC = 2,
    InputButtonD = 3,
    InputButtonAB = 4,
    InputButtonBC = 5,
    InputButtonStart = 6,
    InputButton7 = 7,
    InputButtonCount = 8
};

enum InputSourceId {
    InputSourceNone = -2,
    InputSourceKeyboard = -1
};

struct InputBindings {
    signed char source_id; // Nonnegative IDs index the gamepad records.
    int up;
    int down;
    int left;
    int right;
    int buttons[InputButtonCount];
};

struct HoldCounters {
    int horizontal;
    int vertical;
    int buttons[InputButtonCount];
};

} // namespace th105

// The executable RTTI identifies global classes, shared by every owner.
class CInputManager {
public:
    CInputManager();
    virtual ~CInputManager();
    virtual void update_player_input_counters_from_raw();

    th105::InputBindings bindings;
    th105::HoldCounters hold;

    void reset_counters();
    void assign_bindings(const th105::InputBindings *source);
};

class CInputManagerEx : public CInputManager {
public:
    CInputManagerEx()
    {
        use_injected_input = false;
        injected_mask = 0;
    }

    unsigned short injected_mask;
    // The word from this update, whether sampled locally or injected.
    unsigned short resolved_mask;
    bool use_injected_input;

    // Native slot +4 overrides the base update; there is no third slot.
    virtual void update_player_input_counters_from_raw();
};

typedef char CInputManager_size_must_be_0x60[
    sizeof(CInputManager) == 0x60 ? 1 : -1];
typedef char CInputManagerEx_control_word_layout[
    sizeof(CInputManagerEx) == 0x68 &&
    offsetof(CInputManagerEx, injected_mask) == 0x60 &&
    offsetof(CInputManagerEx, resolved_mask) == 0x62 &&
    offsetof(CInputManagerEx, use_injected_input) == 0x64 ? 1 : -1];

namespace th105 {

using ::CInputManager;
using ::CInputManagerEx;

// A player's input as a fighter reads it: the device manager, and whether
// the profile maps A+B and B+C to buttons of their own (otherwise two
// presses within two frames of each other count as the pair).
struct PlayerInputLink {
    CInputManagerEx *manager;
    unsigned char direct_combo_buttons;
    unsigned char reserved_05[3];
};

struct RawGamepadState {
    int x;
    int y;
    unsigned char reserved_08[0x28];
    unsigned char buttons[32];
};

struct DirectInputBackend {
    DirectInputBackend();
    ~DirectInputBackend();

    void *window_handle;
    void *direct_input;
    void *keyboard_device;
    void *mouse_device;
    std::vector<void *> gamepad_devices;
    unsigned char raw_keyboard_state[256];
    int gamepad_count;
    std::vector<RawGamepadState> gamepad_states;
    std::vector<int> gamepad_button_counts;

    bool is_raw_key_down(unsigned char scan_code) const;
    RawGamepadState *get_gamepad_state(int index);
    int get_gamepad_button_count(int index);
};

extern DirectInputBackend g_direct_input_backend;
void poll_direct_input_gamepads();

} // namespace th105
