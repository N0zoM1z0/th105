#include "battle/collision/Collision.hpp"
#include "battle/spell/SpellRuntime.hpp"

#include <deque>

// The fighters read their hand through this checked deque accessor (0x004399C0).
template th105::FighterSequenceSlot &
std::deque<th105::FighterSequenceSlot>::operator[](unsigned);
