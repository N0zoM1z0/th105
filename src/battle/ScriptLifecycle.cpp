#include "ScriptCommandRegistry.hpp"

extern template void CScript::CommandMap::const_iterator::_Inc();

CScript::CScript()
    : commands(), pending(),
      current_28()
{
    default_factory = 0;
}

CScript::~CScript()
{
    clear_commands();
}

void CScript::clear_commands()
{
    clear_pending_commands();

    for (CommandMap::const_iterator it = commands.begin();
         it != commands.end(); ++it)
        delete it->second;

    commands.clear();

    if (default_factory != 0) {
        delete default_factory;
        default_factory = 0;
    }
}

void CScript::clear_pending_commands()
{
    while (!pending.empty()) {
        CCommandBase *command = pending.back();
        // Native405770 destroys the live command before removing its queue slot.
        delete command;
        pending.pop_back();
    }

}
