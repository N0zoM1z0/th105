#include "battle/scenario/ScriptCommandRegistry.hpp"

// Emit the SDK implementation for the read-only command cursor access.
template CCommandBase *const &std::_Deque_const_iterator<
    CCommandBase *, std::allocator<CCommandBase *>, true>::operator*() const;
