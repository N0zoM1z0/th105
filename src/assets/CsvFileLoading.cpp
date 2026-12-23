#include "assets/FileReaderOperations.hpp"
#include "assets/PaletteData.hpp"
#ifndef TH105_USE_SOURCE_PNG_LIBRARIES
#include "library/ZlibCrcTable.cpp"
#endif
// CSV loading is compiled with the reader, package and CRC code it inlines.
#include "assets/PackageFileIndexNode.cpp"
#include "assets/PackageFileEntry.cpp"
#include "assets/FileReader.cpp"
#include "assets/CaseInsensitivePathHash.cpp"
#include <cstring>
#include <cstdlib>
#include <new>
namespace th105 {
class FileBufferContext {
public:
    unsigned char *data;
    unsigned size;
    FileBufferContext() : data(0), size(0) {}
    ~FileBufferContext()
    {
        if (data)
            delete[] data;
    }
    bool load_plain(const char *);
    bool load_encoded(const char *);
    bool load_text(const char *);
    bool load_csv(const char *);
};
bool FileBufferContext::load_plain(const char *path)
{
    FileReaderOwner file;
    if (!file.open(path))
        return false;
    CFileReader *reader = file.reader;
    size = reader->size();
    if (size != 0) {
        if (data != 0)
            delete[] data;
        data = new unsigned char[size + 1];
        data[size] = 0;
        read_file_buffer(reader, data, size);
    }
    return true;
}
bool FileBufferContext::load_encoded(const char *path)
{
    FileReaderOwner file;
    if (!file.open(path))
        return false;
    CFileReader *reader = file.reader;
    size = reader->size();
    if (size != 0) {
        if (data != 0)
            delete[] data;
        data = new unsigned char[size + 1];
        data[size] = 0;
        read_file_buffer(reader, data, size);
        unsigned char key = 0x8b, delta = 0x71;
        unsigned char *cursor = data;
        for (unsigned i = 0; i < size; ++i, ++cursor) {
            *cursor ^= key;
            key += delta;
            delta -= 107;
        }
    }
    return true;
}
bool FileBufferContext::load_text(const char *path)
{
    if (g_bootstrap_mode.encoded) {
        char encoded[260];
        unsigned length = std::strlen(path);
        strcpy_s(encoded, 260, path);
        std::memcpy(encoded + length - 4, ".cv0", 4);
        return load_encoded(encoded);
    }
    return load_plain(path);
}
bool FileBufferContext::load_csv(const char *path)
{
    if (g_bootstrap_mode.encoded) {
        char encoded[260];
        unsigned length = std::strlen(path);
        strcpy_s(encoded, 260, path);
        std::memcpy(encoded + length - 4, ".cv1", 4);
        return load_encoded(encoded);
    }
    return load_plain(path);
}
}

#include "assets/CsvContext.hpp"

namespace th105 {
void CsvContext::clear_rows() throw()
{
    rows.clear();
}
bool CsvContext::load(const char *path)
{
    FileBufferContext file;
    if (!file.load_csv(path))
        return false;
    parse(reinterpret_cast<const char *>(file.data));
    reset();
    return true;
}
void CsvContext::reset()
{
    row = rows.begin();
    if (row != rows.end())
        field = row->begin();
}
void CsvContext::parse(const char *text)
{
    comment = false;
    quote = false;
    const char *cursor = text;
    clear_rows();
    Row pending;
    std::string value;
    for (; *cursor; ++cursor) {
        switch (*cursor) {
        case '#':
            comment = true;
            break;
        case ',':
            if (!comment) {
                pending.push_back(value);
                value.clear();
            }
            break;
        case '"':
            quote = !quote;
            break;
        case '\r':
            if (quote && !comment) {
                const char character = *cursor;
                value.insert(value.end(), character);
            }
            break;
        case '\n':
            if (quote) {
                if (!comment) {
                    const char character = *cursor;
                    value.insert(value.end(), character);
                }
            } else {
                if (!comment) {
                    pending.push_back(value);
                    value.clear();
                    rows.push_back(pending);
                    pending.clear();
                }
                comment = false;
            }
            break;
        default:
            if (!comment) {
                const char character = *cursor;
                // The ordinary character path constructs the checked end
                // iterator here; the quoted line endings call end().
                value.insert(
                    std::string::iterator(const_cast<char *>(value.data()) + value.size(), &value),
                    character);
            }
            break;
        }
    }
}
}
