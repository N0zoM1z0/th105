#ifndef TH105_PACKAGE_INDEX_CSV_LINK
#include "PackageFileIndexNode.cpp"
#endif

namespace th105 {

unsigned int __cdecl case_insensitive_crc32(const unsigned char *, int);

#ifdef TH105_PACKAGE_INDEX_CSV_LINK
#pragma optimize("t", on)
#else
#pragma optimize("s", on)
#endif
static __forceinline bool update_existing_package_entry(PackageFileIndexNode *&node,
    const char *path, unsigned archive_index, unsigned size, unsigned offset)
{
    while (_stricmp(node->path_00.text, path) != 0) {
        if (node->next_10 == 0)
            return false;
        node = node->next_10;
    }
    node->archive_index_04 = archive_index;
    node->size_08 = size;
    node->offset_0c.value = offset;
    return true;
}

// @41BCF0: the three temporary owners survive through insert().
void __stdcall register_package_file_entry(
    const char *path, unsigned int archive_index,
    unsigned int size, unsigned int offset)
{
    unsigned int hash = case_insensitive_crc32(
        reinterpret_cast<const unsigned char *>(path),
        static_cast<int>(strlen(path)));
    const PackagePath source = {path};
    PackageEntryMap::iterator entry = g_package_archive_store.entries_2c.find(hash);
    if (entry == g_package_archive_store.entries_2c.end()) {
        g_package_archive_store.entries_2c.insert(std::pair<unsigned int, PackageFileIndexNode>(
            hash, PackageFileIndexNode(source, archive_index, size, offset)));
        return;
    }

    PackageFileIndexNode *node = &entry->second;
    if (update_existing_package_entry(node, path, archive_index, size, offset))
        return;
    node->next_10 = new PackageFileIndexNode(source, archive_index, size, offset);
}
#pragma optimize("", on)

} // namespace th105
