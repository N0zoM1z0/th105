#include "assets/FileReader.hpp"
#include "PackageArchiveStore.hpp"
#include <new>
#include <cstring>
#include <stdlib.h>
#include <string>
#include <vector>
#include <windows.h>
#include "assets/PackageFileIndex.hpp"
#include "engine/Mt19937.hpp"
#include "assets/PackageArchiveLoader.hpp"

namespace th105 {

// The original takes its argument in ECX; VC8 derives that from this helper.
static bool load_package_archive_impl(const char *path)
{
    FileHandle file = CreateFileA(path, GENERIC_READ, FILE_SHARE_READ, 0, OPEN_EXISTING,
                                  FILE_ATTRIBUTE_NORMAL, 0);
    if (file == reinterpret_cast<FileHandle>(-1))
        return false;

    unsigned int archive_index = g_package_archive_store.names.size();
    g_package_archive_store.names.push_back(std::string(path));
    const unsigned int archive_count = g_package_archive_store.names.size();
    g_package_archive_store.archive_count = archive_count;

    // Read statuses and counts are ignored; the index metadata is trusted.
    unsigned short entry_count;
    unsigned int index_size;
    unsigned long bytes_read;
    ReadFile(file, &entry_count, 2, &bytes_read, 0);
    ReadFile(file, &index_size, 4, &bytes_read, 0);
    unsigned char *index = new unsigned char[index_size];
    ReadFile(file, index, index_size, &bytes_read, 0);
    CloseHandle(file);

    mt19937_seed_u32(index_size + 6);
    for (unsigned int i = 0; i < index_size; ++i)
        index[i] ^= mt19937_next_u32();

    unsigned char key = 0xc5;
    unsigned char step = 0x83;
    for (unsigned int i = 0; i < index_size; ++i) {
        index[i] ^= key;
        key += step;
        step += 0x53;
    }

    unsigned char *cursor = index;
    // Registration uses the VC8 path length of the file name; the loaded byte
    // length still controls the copy and the terminator.
    char entry_path[_MAX_PATH];
    for (unsigned int i = 0; i < entry_count; ++i) {
        // Entries follow variable-length names, so DWORD fields may be unaligned.
        unsigned int offset;
        std::memcpy(&offset, cursor, sizeof(offset));
        cursor += 4;
        unsigned int size;
        std::memcpy(&size, cursor, sizeof(size));
        cursor += 4;
        unsigned char length = *cursor++;
        std::memcpy(entry_path, cursor, length);
        entry_path[length] = 0;
        cursor += length;
        register_package_file_entry(entry_path, archive_index, size, offset);
    }
    delete[] index;
    return true;
}

bool __cdecl load_package_archive(const char *path)
{
    return load_package_archive_impl(path);
}

} // namespace th105
