#pragma once

#include "assets/ResourceHandleManager.hpp"
#include "assets/ResourceHandleManagerLifetime.hpp"
#include "engine/CCriticalSection.hpp"
#include <deque>
#include <list>
#include <vector>
#include "engine/ScopedCriticalSection.hpp"

namespace th105 {

// The texture service adds eight binding-cache entries after the manager.
struct TextureHandleManager {
    TextureManagerLayout tokens;
    unsigned int cached_handles[8];

    TextureHandleManager()
    {
        for (unsigned stage = 0; stage < 8; ++stage)
            cached_handles[stage] = 0;
    }

    void **lookup_token(unsigned int packed_token);
};

typedef char TextureServiceExtent[sizeof(TextureHandleManager) == 0x84 ? 1 : -1];
typedef char TextureServiceTokenOffset[offsetof(TextureHandleManager, tokens) == 0 ? 1 : -1];
typedef char
    TextureServiceCacheOffset[offsetof(TextureHandleManager, cached_handles) == 0x64 ? 1 : -1];

} // namespace th105
