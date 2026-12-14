#include "FileReader.hpp"
#include "PackageArchiveStore.hpp"

extern "C" __declspec(dllimport) int __stdcall CloseHandle(void *handle);
extern "C" __declspec(dllimport) int __stdcall ReadFile(
    void *file,
    void *buffer,
    unsigned long bytes_to_read,
    unsigned long *bytes_read,
    void *overlapped);
extern "C" __declspec(dllimport) unsigned long __stdcall SetFilePointer(
    void *file,
    long distance,
    long *distance_high,
    unsigned long origin);
extern "C" __declspec(dllimport) unsigned long __stdcall GetFileSize(
    void *file,
    unsigned long *size_high);
extern "C" __declspec(dllimport) void *__stdcall CreateFileA(
    const char *path,
    unsigned long access,
    unsigned long share_mode,
    void *security_attributes,
    unsigned long creation_disposition,
    unsigned long flags,
    void *template_file);

CFileReader::~CFileReader()
{
    if (file != 0)
        CloseHandle(file);
}

bool CFileReader::read(void *destination, th105::FileSize size)
{
    return ReadFile(file, destination, size, &bytes_read, 0) != 0;
}

th105::FileSize CFileReader::last_read_size() const
{
    return bytes_read;
}

long CFileReader::seek(long offset, int origin)
{
    return SetFilePointer(file, offset, 0, origin);
}

th105::FileSize CFileReader::size() const
{
    return GetFileSize(file, 0);
}

bool CPackageFileReader::read(void *destination, th105::FileSize size)
{
    if (entry_offset.value + entry_size < position + size)
        size = entry_offset.value + entry_size - position;

    ReadFile(file, destination, size, &bytes_read, 0);
    if (bytes_read == 0)
        return false;

    position += bytes_read;
    for (th105::FileSize i = 0; i < size; i++)
        static_cast<unsigned char *>(destination)[i] ^= xor_key;
    return true;
}

long CPackageFileReader::seek(long offset, int origin)
{
    switch (origin) {
    case 0:
        position =
            SetFilePointer(file, entry_offset.value + offset, 0, 0) - entry_offset.value;
        return position;
    case 1:
        position = SetFilePointer(file, offset, 0, 1) - entry_offset.value;
        return position;
    case 2:
        position = SetFilePointer(
                       file,
                       entry_size - offset + entry_offset.value,
                       0,
                       0) -
            entry_offset.value;
        return position;
    default:
        return 0;
    }
}

th105::FileSize CPackageFileReader::size() const
{
    return entry_size;
}

inline CFileReader::CFileReader(const char *path)
{
    file = CreateFileA(path, 1, 1, 0, 3, 0x80, 0);
    if (file == reinterpret_cast<th105::FileHandle>(-1))
        file = 0;
}
inline CPackageFileReader::CPackageFileReader(const char *path)
{
    file = th105::open_package_file_entry(path, &entry_size, &entry_offset);
    position = entry_offset.value;
    if (file != 0)
        xor_key = static_cast<unsigned char>((entry_offset.value >> 1) | 0x23);
}

namespace th105 {

FileReaderOwner::~FileReaderOwner()
{
    if (reader != 0)
        delete reader;
}

bool FileReaderOwner::open(const char *path)
{
    if (reader != 0)
        delete reader;
    if (g_package_archive_store.count_38 != 0)
        reader = new CPackageFileReader(path);
    else
        reader = new CFileReader(path);
    if (reader->file == 0) {
        delete reader;
        reader = 0;
        return false;
    }
    return true;
}
} // namespace th105
