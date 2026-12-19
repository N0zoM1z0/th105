// VC8 vector<ReplayStorageSlot> assignment and insertion origin witness.
#include "input/ReplayStorage.hpp"

namespace th105 {

void instantiate_replay_slot_assign(std::vector<ReplayStorageSlot> &slots, unsigned count)
{
    ReplayStorageSlot value = ReplayStorageSlot();
    slots.assign(count, value);
}

}
