#include "Input.hpp"
#include "InputCluster.hpp"
#include "ReplayStorage.hpp"
#include "input/MenuInput.hpp"

namespace th105 {

CInputManagerCluster *get_combined_menu_input()
{
    return &g_combined_menu_input;
}

ReplayStorage *get_replay_storage()
{
    return &g_replay_storage;
}

} // namespace th105
