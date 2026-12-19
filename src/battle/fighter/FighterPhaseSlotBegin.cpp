#include "FighterPhaseContext.hpp"

#include <windows.h>

extern template void std::list<th105::Character *>::push_back(th105::Character *const &);

namespace th105 {

void FighterPhaseContext::begin_slot(unsigned slot)
{
    if (slot > 2)
        return;

    Character *&handle = owned_slots[slot];
    if (handle == 0)
        return;

    active_slots[slot] = 0;
    reset_slot_state();
    released.push_back(handle);
    handle = 0;
    SetEvent(done);
}

} // namespace th105
