#pragma once

#include "assets/ResourceHandleManager.hpp"
#include "assets/ResourceHandleManagerLifetime.hpp"
#include "engine/CriticalSectionWrapper.hpp"
#include <deque>
#include <list>
#include <vector>

namespace th105 {

// Common 0x64 prefix of the resource managers that use the stable slot table.
struct TextureTokenManager {
    void **acquire(ResourceHandleToken &token);
    void release(unsigned int packed_token);

    void *vtable_00;
    std::deque<void *> cells_04;
    std::vector<void **> slots_18;
    std::vector<unsigned int> generations_28;
    std::list<unsigned int> free_slots_38;
    unsigned int generation_44;
    CriticalSectionWrapper lock_48;
};

typedef char TextureTokenManagerSize[sizeof(TextureTokenManager) == 0x64 ? 1 : -1];
typedef char TextureTokenManagerSlots[offsetof(TextureTokenManager, slots_18) == 0x18 ? 1 : -1];
typedef char TextureTokenManagerGenerations[offsetof(TextureTokenManager, generations_28) == 0x28 ? 1 : -1];
typedef char TextureTokenManagerFreeSlots[offsetof(TextureTokenManager, free_slots_38) == 0x38 ? 1 : -1];
typedef char TextureTokenManagerLock[offsetof(TextureTokenManager, lock_48) == 0x48 ? 1 : -1];

// The texture service adds eight binding-cache entries after the manager.
struct CHandleManager4 {
    TextureManagerLayout tokens_00;
    unsigned int cached_handles_64[8];

    CHandleManager4()
    {
        for (unsigned stage = 0; stage < 8; ++stage)
            cached_handles_64[stage] = 0;
    }

    void **lookup_token(unsigned int packed_token);
};

typedef char TextureServiceExtent[sizeof(CHandleManager4) == 0x84 ? 1 : -1];
typedef char TextureServiceTokenOffset[offsetof(CHandleManager4, tokens_00) == 0 ? 1 : -1];
typedef char TextureServiceCacheOffset[offsetof(CHandleManager4, cached_handles_64) == 0x64 ? 1 : -1];

class ScopedTextureTokenLock {
public:
    explicit ScopedTextureTokenLock(CriticalSectionWrapper *lock) : lock_(lock)
    { EnterCriticalSection(&lock_->critical_section_04); }
    ~ScopedTextureTokenLock() { LeaveCriticalSection(&lock_->critical_section_04); }

private:
    CriticalSectionWrapper *lock_;
};

// The concrete texture manager owns the same Win32 lock as the token view.
class ScopedTextureManagerLock {
public:
    explicit ScopedTextureManagerLock(NetworkUdpPacketCriticalSectionView *lock) : lock_(lock)
    { EnterCriticalSection(&lock_->critical_section_04); }
    ~ScopedTextureManagerLock() { LeaveCriticalSection(&lock_->critical_section_04); }

private:
    NetworkUdpPacketCriticalSectionView *lock_;
};

} // namespace th105
