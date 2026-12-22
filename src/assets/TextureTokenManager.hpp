#pragma once

#include "assets/ResourceHandleManager.hpp"
#include "assets/ResourceHandleManagerLifetime.hpp"
#include "engine/CCriticalSection.hpp"
#include <deque>
#include <list>
#include <vector>

namespace th105 {

// Common 0x64 prefix of the resource managers that use the stable slot table.
struct TextureTokenManager {
    void **acquire(ResourceHandleToken &token);
    void release(unsigned int packed_token);

    void *vtable;
    std::deque<void *> cells;
    std::vector<void **> slots;
    std::vector<unsigned int> generations;
    std::list<unsigned int> free_slots;
    unsigned int last_generation;
    CCriticalSection lock;
};

typedef char TextureTokenManagerSize[sizeof(TextureTokenManager) == 0x64 ? 1 : -1];
typedef char TextureTokenManagerSlots[offsetof(TextureTokenManager, slots) == 0x18 ? 1 : -1];
typedef char TextureTokenManagerGenerations[offsetof(TextureTokenManager, generations) == 0x28 ? 1 : -1];
typedef char TextureTokenManagerFreeSlots[offsetof(TextureTokenManager, free_slots) == 0x38 ? 1 : -1];
typedef char TextureTokenManagerLock[offsetof(TextureTokenManager, lock) == 0x48 ? 1 : -1];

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
typedef char TextureServiceCacheOffset[offsetof(TextureHandleManager, cached_handles) == 0x64 ? 1 : -1];

class ScopedTextureTokenLock {
public:
    explicit ScopedTextureTokenLock(CCriticalSection *lock) : lock_(lock)
    { EnterCriticalSection(&lock_->native); }
    ~ScopedTextureTokenLock() { LeaveCriticalSection(&lock_->native); }

private:
    CCriticalSection *lock_;
};

// The concrete texture manager owns the same Win32 lock as the token view.
class ScopedTextureManagerLock {
public:
    explicit ScopedTextureManagerLock(CCriticalSection *lock) : lock_(lock)
    { EnterCriticalSection(&lock_->native); }
    ~ScopedTextureManagerLock() { LeaveCriticalSection(&lock_->native); }

private:
    CCriticalSection *lock_;
};

} // namespace th105
