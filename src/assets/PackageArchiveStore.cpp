#include "PackageArchiveStore.hpp"

namespace th105 {

PackageArchiveStore g_package_archive_store;

PackageArchiveStore::PackageArchiveStore() : archive_count(0)
{
}

PackageArchiveStore::~PackageArchiveStore()
{
    // Both containers and the count are cleared before the members are destroyed.
    names.clear();
    entries.clear();
    archive_count = 0;
}

} // namespace th105
