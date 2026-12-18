#include "ReplayStorage.hpp"

namespace th105 {

ReplayStorageLifetime::ReplayStorageLifetime()
{
    selected_0e0 = &injected[1];
    selected_0d8 = &injected[0];
}

ReplayStorageLifetime g_replay_storage_lifetime;

} // namespace th105
