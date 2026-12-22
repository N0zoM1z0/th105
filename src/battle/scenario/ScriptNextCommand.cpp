#include "ScriptCommandRegistry.hpp"

// This read uses the checked const dereference instantiated in the SDK TU.
extern template CCommandBase *const &std::_Deque_const_iterator<
    CCommandBase *, std::allocator<CCommandBase *>, true>::operator*() const;

CCommandBase *CScript::next_command()
{
    if (cursor == pending.end())
        return 0;
    const PendingCommands::const_iterator &current = cursor;
    CCommandBase *command = *current;
    ++cursor;
    return command;
}
