#pragma once

class CInputManager;
class CInputManagerCluster;

namespace th105 {
struct HoldCounters;
struct ReplayStorage;

// 0x0043B020 and 0x0043B030: the input every menu reads, merged from all
// devices, and its counters.
CInputManagerCluster *get_combined_menu_input();
HoldCounters *get_combined_menu_hold_counters();
// The replay storage: it records the match and plays replays back.
ReplayStorage *get_player2_input();

} // namespace th105
