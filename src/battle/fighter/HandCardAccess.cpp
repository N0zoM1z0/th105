#include "battle/collision/Collision.hpp"
#include "battle/spell/Spell.hpp"

#include <deque>

// The fighters read their hand through this checked deque accessor (0x004399C0).
template th105::HandCard &std::deque<th105::HandCard>::operator[](unsigned);
