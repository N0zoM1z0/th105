#include "Input.hpp"
#include "InputCluster.hpp"
#include "ReplayStorage.hpp"
#include "input/MenuInputRuntime.hpp"
#include "input/Input.hpp"

namespace th105 {

CInputManagerCluster *get_combined_menu_input()
{
    return &g_combined_menu_input;
}

ReplayStorage *get_player2_input()
{
    return &g_replay_storage;
}

} // namespace th105
