#include "FighterPhaseContext.hpp"

extern template void std::list<th105::Character *>::push_back(th105::Character *const &);

namespace th105 {

void FighterPhaseContext::retire_slot(unsigned slot)
{
    if (slot > 2)
        return;

    Character *&owner = owned_slots[slot];
    if (owner == 0)
        return;

    active_slots[slot] = 0;
    rebuild_active_fighters();
    retired_fighters.push_back(owner);
    owner = 0;
    SetEvent(release_event);
}

} // namespace th105
