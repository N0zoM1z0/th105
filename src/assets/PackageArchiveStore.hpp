#pragma once

#include "PackageFileIndexNode.hpp"
#include "engine/CCriticalSection.hpp"
#include <map>
#include <string>
#include <vector>
#include <stddef.h>

namespace th105 {

typedef std::map<unsigned int, PackageFileIndexNode> PackageEntryMap;
typedef std::vector<std::string> PackageArchiveNames;

// The global at 0x007028DC: the package store, its lock and its containers.
struct PackageArchiveStore {
    PackageArchiveStore();
    ~PackageArchiveStore();

    CCriticalSection critical;
    PackageArchiveNames names;
    PackageEntryMap entries;
    unsigned int archive_count;
};

extern PackageArchiveStore g_package_archive_store;

typedef char PackageArchiveStoreSize[sizeof(PackageArchiveStore) == 0x3c ? 1 : -1];
typedef char PackageArchiveNamesOffset[
    offsetof(PackageArchiveStore, names) == 0x1c ? 1 : -1];
typedef char PackageArchiveEntriesOffset[
    offsetof(PackageArchiveStore, entries) == 0x2c ? 1 : -1];
typedef char PackageArchiveCountOffset[
    offsetof(PackageArchiveStore, archive_count) == 0x38 ? 1 : -1];

} // namespace th105
