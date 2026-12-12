// Real source context for the archive loader, its index and store lifetime.
// The public wrapper keeps the loader's compiler-private entry observable.
#include <stddef.h>

// Keep placement delete callable in the vector's construction rollback.
// The matching SDK definition is compiled as COFF outside this CIL input.
#define __PLACEMENT_NEW_INLINE
inline void *__cdecl operator new(size_t, void *where) throw() { return where; }
void __cdecl operator delete(void *, void *) throw();

#include <string>

// Keep the real cdecl allocation used by the checked vector's slow path.
extern template std::string *std::_Allocate(unsigned int, std::string *);

#include "library/PackageIndexTreeInsert.hpp"

#include "PackageArchiveStore.cpp"
#include "PackageFileIndexRuntime.cpp"
#include "engine/CriticalSectionWrapper.cpp"
#include "engine/Mt19937.cpp"
#include "PackageArchiveLoader.cpp"
