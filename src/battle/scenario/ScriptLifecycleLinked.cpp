#include "library/ScriptFactoryTree.hpp"

extern template ScriptFactoryTree::_Nodeptr ScriptFactoryTree::_Max(ScriptFactoryTree::_Nodeptr);
extern template void ScriptFactoryTree::_Lrotate(ScriptFactoryTree::_Nodeptr);
extern template void ScriptFactoryTree::_Rrotate(ScriptFactoryTree::_Nodeptr);

#include "ScriptLifecycle.cpp"
