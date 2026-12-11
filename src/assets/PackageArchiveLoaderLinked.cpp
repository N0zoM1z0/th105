// Real source context for the archive loader, its index and store lifetime.
// The public wrapper keeps the loader's compiler-private entry observable.
#include <string>

// Keep the real cdecl allocation used by the checked vector's slow path.
extern template std::string *std::_Allocate(unsigned int, std::string *);

#include "library/PackageIndexTree.hpp"
extern template void PackageIndexTree::_Rrotate(PackageIndexTree::_Nodeptr);

#include "PackageArchiveStore.cpp"
#include "PackageFileIndexRuntime.cpp"
#include "engine/CriticalSectionWrapper.cpp"
#include "engine/Mt19937.cpp"
#include "PackageArchiveLoader.cpp"
