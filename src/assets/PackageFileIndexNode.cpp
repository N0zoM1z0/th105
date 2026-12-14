#include <stdlib.h>
#include <string.h>
#include <new>
#include <map>
#include "PackageFileIndexNode.hpp"
#include "PackageArchiveStore.hpp"

namespace th105 {

#ifdef TH105_PACKAGE_INDEX_CSV_LINK
__declspec(noinline)
#endif
PackageFileIndexNode::PackageFileIndexNode(
    PackagePath source, unsigned int archive_index,
    unsigned int size, unsigned int offset)
{
    const char *const path = source.text;
    size_t length = strlen(path) + 1;
    path_00.text = new char[length];
    strcpy_s(path_00.text, length, path);
    archive_index_04 = archive_index;
    size_08 = size;
    offset_0c.value = offset;
    next_10 = 0;
}

PackageFileIndexNode::PackageFileIndexNode(const PackageFileIndexNode &other)
{
    size_t length = strlen(other.path_00.text) + 1;
    path_00.text = new char[length];
    strcpy_s(path_00.text, length, other.path_00.text);
    archive_index_04 = other.archive_index_04;
    size_08 = other.size_08;
    offset_0c = other.offset_0c;
    next_10 = other.next_10;
}

PackageFileIndexNode::~PackageFileIndexNode()
{
    if (path_00.text != 0)
        delete[] path_00.text;
    if (next_10 != 0)
        delete next_10;
}


} // namespace th105
