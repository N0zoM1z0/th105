#pragma once

#include "PackageExtentValues.hpp"

namespace th105 {

// This is a borrowed filename. The node constructor makes its own copy.
struct PackagePath {
    const char *text;
};
typedef char PackagePathSize[sizeof(PackagePath) == 4 ? 1 : -1];

// Current 1.06a package lookup @41BFA0 fixes the three scalar roles.
struct PackageFilename {
    char *text;
    const char *c_str() const { return text; }
};
typedef char PackageFilenameSize[sizeof(PackageFilename) == 4 ? 1 : -1];

struct PackageFileIndexNode {
    PackageFilename path_00;
    unsigned int archive_index_04;
    unsigned int size_08;
    PackageByteOffset offset_0c;
    PackageFileIndexNode *next_10;

    PackageFileIndexNode(PackagePath source, unsigned int archive_index,
                         unsigned int size, unsigned int offset);
    PackageFileIndexNode(const PackageFileIndexNode &other);
    ~PackageFileIndexNode();
};

typedef char PackageFileIndexNodeSize[
    sizeof(PackageFileIndexNode) == 0x14 ? 1 : -1];

} // namespace th105
