#include "NetworkOwners.hpp"

namespace th105 {

// The match has ended: the replay ends at the frames recorded so far.
void CNetworkBase::mark_replay_end()
{
    if (replay_end == 0)
        replay_end = replay_values.size();
}

} // namespace th105
