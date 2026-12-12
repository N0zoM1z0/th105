#include "FileReader.hpp"
#include "PackageArchiveStore.hpp"
#include "PackageFileIndexNode.hpp"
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

// @41BFA0: behavior reviewed; standalone STL call boundaries remain nonexact.
FileHandle __stdcall open_package_file_entry(
    const char *path, FileSize *entry_size, FileSize *volatile entry_offset)
{
    unsigned int hash = case_insensitive_crc32(
        reinterpret_cast<const unsigned char *>(path),
        static_cast<int>(std::strlen(path)));
    PackageEntryMap::iterator entry = g_package_archive_store.entries_2c.find(hash);
    if (entry == g_package_archive_store.entries_2c.end())
        return 0;

    PackageFileIndexNode *node = &entry->second;
    if (node->next_10 != 0) {
        const char *const first_name = node->path_00;
        if (_stricmp(first_name, path) != 0) {
            do {
                node = node->next_10;
                if (node == 0)
                    return 0;
            } while (_stricmp(node->path_00, path) != 0);
        }
    }

    struct ArchiveSelection {
        FileSize size;
        unsigned int index;
    };
    const ArchiveSelection selection = {node->size_08, node->archive_index_04};
    // Publish size before reading the offset; the seek reloads the output
    // pointer after CreateFileA rather than keeping it in a callee-saved register.
    volatile FileSize *const size_output = entry_size;
    *size_output = selection.size;
    const FileSize archive_offset = node->offset_0c;
    *entry_offset = archive_offset;
    FileHandle file = CreateFileA(
        g_package_archive_store.names_1c[selection.index].c_str(),
        0x80000000u, 1, 0, 3, 0x80, 0);
    if (file != reinterpret_cast<FileHandle>(-1)) {
        SetFilePointer(file, *entry_offset, 0, 0);
        return file;
    }
    return 0;
}

} // namespace th105
