#pragma once

#include "assets/FileReader.hpp"

namespace th105 {

// Takes the destination and length before the virtual reader call.
inline bool read_file_buffer(CFileReader *file, void *destination, FileSize size)
{
    return file->read(destination, size);
}

} // namespace th105
