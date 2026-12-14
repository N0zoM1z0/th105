#pragma once

namespace th105 {

// Byte displacement of an entry within its package archive.
struct PackageByteOffset {
    unsigned long value;
};
typedef char PackageByteOffsetSize[sizeof(PackageByteOffset) == 4 ? 1 : -1];

} // namespace th105
