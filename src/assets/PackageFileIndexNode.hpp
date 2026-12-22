#pragma once

#include "PackageExtentValues.hpp"

namespace th105 {

// This is a borrowed filename. The node constructor makes its own copy.
struct PackagePath {
    const char *text;
};
typedef char PackagePathSize[sizeof(PackagePath) == 4 ? 1 : -1];

// Current 1.06a package lookup @41BFA0 fixes the three scalar roles.
struct PackageFileIndexNode {
    char *path;
    unsigned int archive_index;
    unsigned int size;
    PackageByteOffset offset;
    PackageFileIndexNode *next;

    PackageFileIndexNode(PackagePath source, unsigned int archive_index,
                         unsigned int size, unsigned int offset);
    PackageFileIndexNode(const PackageFileIndexNode &other);
    ~PackageFileIndexNode();
};

typedef char PackageFileIndexNodeSize[
    sizeof(PackageFileIndexNode) == 0x14 ? 1 : -1];

} // namespace th105
