#pragma once

class CInputManager;

namespace th105 {
struct BattleInputGate;
struct MenuInput;

MenuInput *get_combined_menu_input();
BattleInputGate *get_player2_input();

} // namespace th105
