#pragma once

#include <map>
#include <deque>
#include <string>
#include <stddef.h>

// CScenarioData embeds this command registry at +0x35C. CScript is 0x34
// bytes: the command map, the default factory, an owned command deque and
// its 12-byte checked iterator; +0x10 is never initialized. Creating a
// command and parsing it are separate virtual calls, and pending values are
// CCommandBase objects, not factories.
#include "ScriptCommand.hpp"

class CScript {
public:
    class CCommandFactoryBase {
    public:
        virtual ~CCommandFactoryBase() {}
        virtual CCommandBase *create() = 0;
    };

    template <class Command>
    class CCommandFactory : public CCommandFactoryBase {
    public:
        explicit CCommandFactory(int command_id)
            : command_id(command_id)
        {
        }

        virtual CCommandBase *create();

        int command_id;
    };

    typedef std::map<std::string, CCommandFactoryBase *> CommandMap;

    CScript();
    ~CScript();
    void clear_commands();
    CCommandBase *next_command();
    void seek(int index) { cursor = pending.begin() + index; }
    bool load(const char *path, int option);
    void clear_pending_commands();

    template <class Command>
    void register_command(int command_id, std::string name);

    CommandMap commands;
    CCommandFactoryBase *default_factory;
    void *runtime;
    typedef std::deque<CCommandBase *> PendingCommands;
    PendingCommands pending;
    PendingCommands::iterator cursor;
};

typedef char CScriptCommandMap_size_must_be_0x0c[
    sizeof(CScript::CommandMap) == 0x0c ? 1 : -1];
typedef char CScript_iterator_size_must_be_0x0c[
    sizeof(CScript::PendingCommands::iterator) == 0x0c ? 1 : -1];
typedef char CScript_iterator_offset_must_be_0x28[
    offsetof(CScript, cursor) == 0x28 ? 1 : -1];
typedef char CScript_size_must_be_0x34[
    sizeof(CScript) == 0x34 ? 1 : -1];
