#pragma once

#include <stddef.h>

namespace th105 {

// The x86 token passed by value to release_handle and written by acquire.
// The low word selects pool storage; the high word identifies its live use.
struct ObjectPoolHandle {
    unsigned short slot;
    unsigned short generation;
};

typedef char ObjectPoolHandle_layout[sizeof(ObjectPoolHandle) == 4 &&
                                             offsetof(ObjectPoolHandle, slot) == 0 &&
                                             offsetof(ObjectPoolHandle, generation) == 2
                                         ? 1
                                         : -1];

} // namespace th105
