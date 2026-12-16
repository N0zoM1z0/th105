#include "FighterPhaseContext.hpp"
#include "BattleSetup.hpp"

#include <windows.h>

extern template void std::list<th105::FighterPhaseInitRequest>::push_back(const th105::FighterPhaseInitRequest &);

namespace th105 {

void FighterPhaseContext::initialize_slot(
    unsigned slot,
    MatchSetup::Side *side,
    bool asynchronous)
{
    if (slot > 2)
        return;

    begin_slot(slot);
    if (asynchronous) {
        FighterPhaseInitRequest request = {slot, side};
        pending_00.push_back(request);
        SetEvent(wake_20);
        return;
    }

    reinterpret_cast<BattleSlotState *>(this)->create_fighter_for_slot(slot, side);
}

} // namespace th105
