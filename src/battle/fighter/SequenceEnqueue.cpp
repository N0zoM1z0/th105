// Native VC8 deque providers for the shared sequence record.
#include "battle/spell/SpellRuntime.hpp"
#include <deque>

template void std::deque<th105::FighterSequenceSlot>::push_back(const value_type &);
template void std::deque<th105::FighterSequenceSlot>::_Tidy();
