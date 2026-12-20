#pragma once

namespace th105 {

// The low ten bits carry fighter directions and buttons. Only side 0's
// replay word carries menu-key presses in the remaining bits, and the
// recorder sets those bits only offline. Network input sends the low ten.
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
