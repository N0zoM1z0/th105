#include "Input.hpp"
#include "InputCluster.hpp"
#include "ReplayStorage.hpp"

namespace th105 {

extern CInputManagerCluster g_combined_menu_input;

CInputManagerCluster *get_combined_menu_input()
{
    return &g_combined_menu_input;
}

BattleInputGate *get_player2_input()
{
    return reinterpret_cast<BattleInputGate *>(&g_replay_storage_lifetime);
}

} // namespace th105
