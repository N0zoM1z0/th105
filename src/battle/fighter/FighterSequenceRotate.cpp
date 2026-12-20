#include <deque>
#include "battle/animation/EffectSprite.hpp"
#include "battle/collision/Collision.hpp"

namespace th105 {

// Copy the whole card, including its sprite, before removing it from the hand.
unsigned char Character::rotate_front_spell_sequence_entry_to_back()
{
    unsigned count = hand.size();
    if (count > 0) {
        FighterSequenceSlot card = hand.front();
        hand.pop_front();
        hand.push_back(card);
        unsigned char updated_count = static_cast<unsigned char>(
            hand.size());
        hand_count = static_cast<signed char>(updated_count);
        return updated_count;
    }
    return static_cast<unsigned char>(count);
}

} // namespace th105
