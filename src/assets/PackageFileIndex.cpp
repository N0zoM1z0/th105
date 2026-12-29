#include "assets/CaseInsensitivePathHash.hpp"
#include "assets/PackageFileIndex.hpp"
#ifndef TH105_PACKAGE_INDEX_CSV_LINK
#include "PackageFileIndexNode.cpp"
#endif

namespace th105 {

#ifdef TH105_PACKAGE_INDEX_CSV_LINK
#pragma optimize("t", on)
#else
#pragma optimize("s", on)
#endif
static __forceinline bool update_existing_package_entry(PackageFileIndexNode *&node,
                                                        const char *path, unsigned archive_index,
                                                        unsigned size, unsigned offset)
{
    while (_stricmp(node->path, path) != 0) {
        if (node->next == 0)
            return false;
        node = node->next;
    }
    node->archive_index = archive_index;
    node->size = size;
    node->offset.value = offset;
    return true;
}

// 0x0041BCF0: the three temporary owners live until insert returns.
void __stdcall register_package_file_entry(const char *path, unsigned int archive_index,
                                           unsigned int size, unsigned int offset)
{
    unsigned int hash =
        case_insensitive_crc32(reinterpret_cast<const unsigned char *>(path), strlen(path));
    const PackagePath source = {path};
    PackageEntryMap::iterator entry = g_package_archive_store.entries.find(hash);
    if (entry == g_package_archive_store.entries.end()) {
        g_package_archive_store.entries.insert(std::pair<unsigned int, PackageFileIndexNode>(
            hash, PackageFileIndexNode(source, archive_index, size, offset)));
        return;
    }

    PackageFileIndexNode *node = &entry->second;
    if (update_existing_package_entry(node, path, archive_index, size, offset))
        return;
    node->next = new PackageFileIndexNode(source, archive_index, size, offset);
}
#pragma optimize("", on)

} // namespace th105
