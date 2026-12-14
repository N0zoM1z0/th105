#include "FileReader.hpp"
#include "PackageArchiveStore.hpp"
#include "PackageFileIndexNode.hpp"
#include <windows.h>
#include <map>
#include <string>
#include <vector>
#include <cstring>

namespace th105 {



unsigned int __cdecl case_insensitive_crc32(const unsigned char *, int);

typedef char PackageMapSize[sizeof(PackageEntryMap) == 12 ? 1 : -1];
typedef char PackageVectorSize[sizeof(PackageArchiveNames) == 16 ? 1 : -1];
typedef char PackageStringSize[sizeof(std::string) == 28 ? 1 : -1];
typedef char PackageIteratorSize[sizeof(PackageEntryMap::iterator) == 8 ? 1 : -1];

// 0x0041BFA0: compare through exact-first-csv-file-loading.
FileHandle __stdcall open_package_file_entry(
    const char *path, FileSize *entry_size, PackageByteOffset *volatile entry_offset)
{
    unsigned int hash = case_insensitive_crc32(
        reinterpret_cast<const unsigned char *>(path),
        static_cast<int>(std::strlen(path)));
    PackageEntryMap::iterator entry = g_package_archive_store.entries_2c.find(hash);
    if (entry == g_package_archive_store.entries_2c.end())
        return 0;

    PackageFileIndexNode *node = &entry->second;
    if (node->next_10) {
        for (;;) {
            const char *const name = node->path_00;
            if (_stricmp(name, path) == 0)
                break;
            node = node->next_10;
            if (!node)
                return 0;
        }
    }

    const unsigned int index = node->archive_index_04;
    // Publish size before reading the offset; the seek reloads the output
    // pointer after CreateFileA rather than keeping it in a callee-saved register.
    *entry_size = node->size_08;
    *entry_offset = node->offset_0c;
    FileHandle file = CreateFileA(
        g_package_archive_store.names_1c[index].c_str(),
        GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    if (file != INVALID_HANDLE_VALUE) {
        SetFilePointer(file, entry_offset->value, NULL, FILE_BEGIN);
        return file;
    }
    return 0;
}

} // namespace th105
