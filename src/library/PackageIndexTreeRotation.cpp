#include "PackageIndexTree.hpp"

// Out of line: the unique-key insert calls the SDK rotation.
template __declspec(noinline) void PackageIndexTree::_Rrotate(PackageIndexTree::_Nodeptr);
