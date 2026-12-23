#include "ScriptFactoryTree.hpp"

// Read-only traversal.
template __declspec(dllexport) __declspec(noinline) ScriptFactoryTree::_Nodeptr
    ScriptFactoryTree::_Max(ScriptFactoryTree::_Nodeptr);
