#include "ReplayStorage.hpp"

namespace th105 {

ReplayStorage::ReplayStorage()
{
    links[1].manager = &injected[1];
    links[0].manager = &injected[0];
}

ReplayStorage g_replay_storage;

} // namespace th105
