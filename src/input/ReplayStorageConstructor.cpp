#include "ReplayStorage.hpp"

namespace th105 {

ReplayStorageLifetime::ReplayStorageLifetime()
{
    selected_0e0 = &injected_08[1];
    selected_0d8 = &injected_08[0];
}

ReplayStorageLifetime g_replay_storage_lifetime;

} // namespace th105
