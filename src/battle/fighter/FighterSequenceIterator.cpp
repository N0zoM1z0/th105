#include "battle/collision/Collision.hpp"

namespace th105 {

extern "C" void __cdecl _invalid_parameter_noinfo(void);

struct FighterSequenceIterator {
    unsigned unknown_00;
    FighterSequenceController *owner;
    unsigned absolute_position;

    FighterSequenceSlot *dereference_checked();
};

typedef char FighterSequenceIterator_size_must_be_0x0c[
    sizeof(FighterSequenceIterator) == 0x0c ? 1 : -1];

FighterSequenceSlot *FighterSequenceIterator::dereference_checked()
{
    const unsigned position = absolute_position;

    if (owner == 0) {
        _invalid_parameter_noinfo();
    }

    if (absolute_position >= owner->head_0c + owner->live_count) {
        _invalid_parameter_noinfo();
    }

    if (owner->slot_capacity > position) {
        return owner->slots_04[position];
    }
    return owner->slots_04[position - owner->slot_capacity];
}

} // namespace th105
