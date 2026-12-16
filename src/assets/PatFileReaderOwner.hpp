#pragma once

#include "FileReader.hpp"

namespace th105 {

// The PAT loaders keep construction out of line. Opening and destruction
// use the same package/plain reader owner as the other resource loaders.
class PatFileReaderOwner : public FileReaderOwner {
public:
    PatFileReaderOwner();
};

typedef char PatFileReaderOwnerSize[sizeof(PatFileReaderOwner) == 4 ? 1 : -1];

} // namespace th105
