#include "../../src/battle/EffectSprite.hpp"

#include <deque>

namespace th105 {

struct HandCardGenerated {
    short record_id_00;
    unsigned short field_02;
    CSprite sprite_04;
};

typedef char HandCardGenerated_size_must_be_0x98[
    sizeof(HandCardGenerated) == 0x98 ? 1 : -1];

typedef std::deque<HandCardGenerated> HandCardDequeGenerated;

void probe_fighter_sequence_deque_push(
    HandCardDequeGenerated &items,
    const HandCardGenerated &value)
{
    items.push_back(value);
}

HandCardDequeGenerated::iterator probe_fighter_sequence_deque_erase_range(
    HandCardDequeGenerated &items,
    HandCardDequeGenerated::iterator first,
    HandCardDequeGenerated::iterator last)
{
    return items.erase(first, last);
}

void probe_fighter_sequence_deque_lifetime()
{
    HandCardDequeGenerated items;
}

} // namespace th105
