#include "FighterPhaseContext.hpp"

extern template void std::list<th105::FighterPhaseInitRequest>::push_back(const th105::FighterPhaseInitRequest &);

namespace th105 {

void FighterPhaseContext::initialize_slot(
    unsigned slot,
    MatchSetup::Side *side,
    bool asynchronous)
{
    if (slot > 2)
        return;

    retire_slot(slot);
    if (asynchronous) {
        FighterPhaseInitRequest request = {slot, side};
        load_requests.push_back(request);
        SetEvent(load_event);
        return;
    }

    create_fighter_for_slot(slot, side);
}

} // namespace th105
