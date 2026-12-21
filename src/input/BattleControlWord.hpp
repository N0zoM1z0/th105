#pragma once

namespace th105 {

// CInputManagerEx's local input word includes all eight button slots.
enum LogicalInputBits {
    PLAYER_INPUT_UP = 0x0001,
    PLAYER_INPUT_DOWN = 0x0002,
    PLAYER_INPUT_LEFT = 0x0004,
    PLAYER_INPUT_RIGHT = 0x0008,
    PLAYER_INPUT_A = 0x0010,
    PLAYER_INPUT_B = 0x0020,
    PLAYER_INPUT_C = 0x0040,
    PLAYER_INPUT_D = 0x0080,
    PLAYER_INPUT_AB = 0x0100,
    PLAYER_INPUT_BC = 0x0200,
    PLAYER_INPUT_START = 0x0400,
    PLAYER_INPUT_BUTTON_7 = 0x0800
};

// Replay and network fighter input keeps only directions and the six
// action buttons. Side 0's offline replay word uses the high six bits
// for menu keys, not for the local Start and eighth-button slots.
enum BattleControlBits {
    BATTLE_PLAYER_INPUT_MASK = 0x03ff,
    REPLAY_CONTROL_F7 = 0x0400,
    REPLAY_CONTROL_F6 = 0x0800,
    REPLAY_CONTROL_F5 = 0x1000,
    REPLAY_CONTROL_F3 = 0x2000,
    REPLAY_CONTROL_F2 = 0x4000,
    REPLAY_CONTROL_F1 = 0x8000
};

enum ReplayMenuScanCode {
    REPLAY_SCAN_F1 = 59,
    REPLAY_SCAN_F2 = 60,
    REPLAY_SCAN_F3 = 61,
    REPLAY_SCAN_F5 = 63,
    REPLAY_SCAN_F6 = 64,
    REPLAY_SCAN_F7 = 65
};

} // namespace th105
