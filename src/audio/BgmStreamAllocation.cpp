#include "audio/BgmService.hpp"
#include "assets/ResourceHandleManager.hpp"
#include <new>

namespace th105 {

struct BgmAllocationLock {
    explicit BgmAllocationLock(CCriticalSection *section) : lock(section)
    {
        EnterCriticalSection(&lock->native);
    }
    ~BgmAllocationLock()
    {
        LeaveCriticalSection(&lock->native);
    }
    CCriticalSection *lock;
};

BgmStreamRuntime *BgmStreamManager::acquire(BgmHandleResult &result)
{
    BgmAllocationLock lock(&lock);
    ResourceHandleToken &token = *reinterpret_cast<ResourceHandleToken *>(&result.value);
    unsigned slot;
    if (free.empty()) {
        slot = streams.size();
        if (++last_generation > 0xffff)
            last_generation = 1;
        token.slot = static_cast<unsigned short>(slot);
        token.generation = static_cast<unsigned short>(last_generation);
        streams.push_back(new BgmStreamRuntime);
        generations.push_back(token.generation);
    } else {
        slot = free.back();
        if (++last_generation > 0xffff)
            last_generation = 1;
        token.slot = static_cast<unsigned short>(slot);
        token.generation = static_cast<unsigned short>(last_generation);
        free.pop_back();
        const unsigned generation = token.generation;
        generations[slot] = generation;
        BgmStreamRuntime *stream = streams.at(slot);
        if (stream)
            new (stream) BgmStreamRuntime;
    }
    return streams.at(slot);
}

BgmHandleResult BgmService::allocate_handle()
{
    BgmHandleResult result;
    manager.acquire(result);
    return result;
}

BgmStreamManager::~BgmStreamManager()
{
    for (unsigned index = 0; index < streams.size(); ++index)
        delete streams[index];
}

BgmStreamManager::BgmStreamManager()
{
    last_generation = 0;
}

} // namespace th105
