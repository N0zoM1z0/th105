#include "FighterPhaseContext.hpp"

#include <windows.h>

extern template void std::list<th105::FighterPhaseObjectView *>::push_back(th105::FighterPhaseObjectView *const &);

namespace th105 {

void FighterPhaseContext::begin_slot(unsigned slot)
{
    if (slot > 2)
        return;

    FighterPhaseObjectView *&handle = owned_slots[slot];
    if (handle == 0)
        return;

    active_slots[slot] = 0;
    reset_slot_state_465040();
    released.push_back(handle);
    handle = 0;
    SetEvent(done);
}

} // namespace th105
