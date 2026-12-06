// Real source context for the archive loader, its index and store lifetime.
// The public wrapper keeps the loader's compiler-private entry observable.
#include "PackageArchiveStore.cpp"
#include "PackageFileIndexRuntime.cpp"
#include "engine/CriticalSectionWrapper.cpp"
#include "engine/Mt19937.cpp"
#include "PackageArchiveLoader.cpp"
