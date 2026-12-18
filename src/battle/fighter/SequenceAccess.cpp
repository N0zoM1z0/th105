#include "battle/collision/Collision.hpp"
#include "battle/spell/SpellRuntime.hpp"

#include <deque>

// The fighter input-policy views share this checked VC8 deque accessor.
template th105::FighterSequenceSlot &
std::deque<th105::FighterSequenceSlot>::operator[](unsigned);

namespace th105 {

extern "C" void __cdecl _invalid_parameter_noinfo(void);

FighterSequenceSlot *FighterSequenceController::entry_at_checked(int index)
{
    unsigned absolute = head_0c;
    if (absolute > live_count + absolute) {
        _invalid_parameter_noinfo();
    }

    const unsigned original = head_0c;
    const unsigned offset = static_cast<unsigned>(index);
    unsigned end = live_count;
    absolute += offset;
    end += original;
    if (absolute > end || absolute < original) {
        _invalid_parameter_noinfo();
    }
    if (absolute >= live_count + head_0c) {
        _invalid_parameter_noinfo();
    }

    if (slot_capacity <= absolute) {
        FighterSequenceSlot **slots = slots_04;
        absolute -= slot_capacity;
        return slots[absolute];
    }
    FighterSequenceSlot **slots = slots_04;
    return slots[absolute];
}

} // namespace th105
