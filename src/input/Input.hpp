#pragma once

class CInputManager;
class CInputManagerCluster;

namespace th105 {
struct BattleInputGate;

// 0x0043B020 and 0x0043B030: the input every menu reads, merged from all
// devices, and its counters.
CInputManagerCluster *get_combined_menu_input();
int *get_combined_menu_input_counters();
BattleInputGate *get_player2_input();

} // namespace th105
