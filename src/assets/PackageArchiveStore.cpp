#include "PackageArchiveStore.hpp"

namespace th105 {

PackageArchiveStore g_package_archive_store;

PackageArchiveStore::PackageArchiveStore() : archive_count(0)
{
}

PackageArchiveStore::~PackageArchiveStore()
{
    // The target clears both containers and count before member destruction.
    names.clear();
    entries.clear();
    archive_count = 0;
}

} // namespace th105
