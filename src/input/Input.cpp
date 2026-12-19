#include "Input.hpp"
#include "InputCluster.hpp"
#include "ReplayStorage.hpp"

namespace th105 {

extern CInputManagerCluster g_combined_menu_input;

CInputManagerCluster *get_combined_menu_input()
{
    return &g_combined_menu_input;
}

ReplayStorage *get_player2_input()
{
    return &g_replay_storage;
}

} // namespace th105
