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
PackageFileIndexNode::PackageFileIndexNode(PackagePath source, unsigned int archive_index,
                                           unsigned int size, unsigned int offset)
{
    const char *const source_path = source.text;
    size_t length = strlen(source_path) + 1;
    path = new char[length];
    strcpy_s(path, length, source_path);
    this->archive_index = archive_index;
    this->size = size;
    this->offset.value = offset;
    next = 0;
}

PackageFileIndexNode::PackageFileIndexNode(const PackageFileIndexNode &other)
{
    size_t length = strlen(other.path) + 1;
    path = new char[length];
    strcpy_s(path, length, other.path);
    archive_index = other.archive_index;
    size = other.size;
    offset = other.offset;
    next = other.next;
}

PackageFileIndexNode::~PackageFileIndexNode()
{
    if (path != 0)
        delete[] path;
    if (next != 0)
        delete next;
}

} // namespace th105
