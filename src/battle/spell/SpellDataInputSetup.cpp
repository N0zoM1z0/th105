#include "SpellData.hpp"

#include <deque>

namespace th105 {

typedef std::deque<short> NativeShortDeque;

// 0x004324F0 preserves a nullable Side+0x08 payload boundary.  The two
// destination fields are the native 0x14-byte VC8 deque representation; use
// its real assignment rather than a raw-header copy so ownership is retained.
void SpellDeck::initialize_side_payload(
    const ShortDeque8 *payload)
{
    if (payload) {
        loaded_spell_ids =
            *reinterpret_cast<const NativeShortDeque *>(payload);
        selection_ids =
            *reinterpret_cast<const NativeShortDeque *>(payload);
    }
}

void SpellDeck::set_sequence_mode(unsigned char value)
{
    selection_ids = loaded_spell_ids;
    if (value != 0)
        shuffle_selection();
}

} // namespace th105
