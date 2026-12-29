#pragma once

#include "battle/scenario/ScriptCommandRegistry.hpp"

typedef std::_Tree<
    std::_Tmap_traits<std::string, CScript::CCommandFactoryBase *, std::less<std::string>,
                      CScript::CommandMap::allocator_type, false> >
    ScriptFactoryTree;
