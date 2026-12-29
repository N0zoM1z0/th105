#pragma once

#include "PackageExtentValues.hpp"
#include <windows.h>

namespace th105 {

typedef void *FileHandle;
typedef unsigned long FileSize;

class FileReaderOwner;

// The origin argument of the reader and Ogg seek callbacks.
enum StreamSeekOrigin {
    StreamSeekSet = 0,
    StreamSeekCurrent = 1,
    StreamSeekEnd = 2,
};

} // namespace th105

class CFileReader {
public:
    CFileReader() : file(0) {}
    explicit CFileReader(const char *path)
    {
        file = CreateFileA(path, FILE_READ_DATA, FILE_SHARE_READ, 0, OPEN_EXISTING,
                           FILE_ATTRIBUTE_NORMAL, 0);
        if (file == reinterpret_cast<th105::FileHandle>(-1))
            file = 0;
    }

    virtual ~CFileReader();
    virtual bool read(void *destination, th105::FileSize size);
    virtual th105::FileSize last_read_size() const;
    virtual long seek(long offset, int origin);
    virtual th105::FileSize size() const;

    bool is_open() const { return file != 0; }

protected:
    friend class th105::FileReaderOwner;

    th105::FileHandle file;
    th105::FileSize bytes_read;
};

namespace th105 {

using ::CFileReader;

} // namespace th105

class CFileWriter {
public:
    explicit CFileWriter(const char *path)
    {
        file = CreateFileA(path, GENERIC_WRITE, 0, 0, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, 0);
        if (file == reinterpret_cast<th105::FileHandle>(-1))
            file = 0;
    }

    virtual ~CFileWriter()
    {
        if (file != 0)
            CloseHandle(file);
    }

    virtual bool write(const void *source, th105::FileSize size)
    {
        return WriteFile(file, source, size, &bytes_written, 0) != 0;
    }

    virtual th105::FileSize last_write_size() const { return bytes_written; }

    virtual long seek(long offset, int origin) { return SetFilePointer(file, offset, 0, origin); }

    bool is_open() const { return file != 0; }

protected:
    th105::FileHandle file;
    th105::FileSize bytes_written;
};

namespace th105 {

using ::CFileWriter;

} // namespace th105

class CPackageFileReader : public CFileReader {
public:
    explicit CPackageFileReader(const char *path);
    virtual bool read(void *destination, th105::FileSize size);
    virtual long seek(long offset, int origin);
    virtual th105::FileSize size() const;

    th105::FileSize entry_size;
    th105::PackageByteOffset entry_offset;
    th105::FileSize position;
    unsigned char xor_key;
};

namespace th105 {

using ::CPackageFileReader;

class FileReaderOwner {
public:
    FileReaderOwner() : reader(0) {}
#ifdef TH105_FILE_READER_OWNER_DTOR_VISIBLE
    ~FileReaderOwner()
    {
        if (reader != 0)
            delete reader;
    }
#else
    ~FileReaderOwner();
#endif

    bool open(const char *path);

    CFileReader *reader;
};

struct PackageByteOffset;

FileHandle __stdcall open_package_file_entry(const char *path, FileSize *entry_size,
                                             PackageByteOffset *entry_offset);
} // namespace th105
