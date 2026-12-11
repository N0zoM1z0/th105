#include "ScriptFactoryTree.hpp"

// Retain the cdecl entry while keeping this read-only traversal visible to LTCG.
template __declspec(dllexport) __declspec(noinline) ScriptFactoryTree::_Nodeptr
ScriptFactoryTree::_Max(ScriptFactoryTree::_Nodeptr);
