#include "audio/BgmService.hpp"
#include "assets/ResourceHandleManager.hpp"
#include <new>

namespace th105 {

struct BgmAllocationLock {
    explicit BgmAllocationLock(CriticalSectionWrapper *p) : lock(p)
    {
        EnterCriticalSection(&lock->critical_section_04);
    }
    ~BgmAllocationLock()
    {
        LeaveCriticalSection(&lock->critical_section_04);
    }
    CriticalSectionWrapper *lock;
};

BgmStreamRuntime *BgmStreamManager::acquire(BgmHandleResult &result)
{
    BgmAllocationLock lock(&lock_34);
    ResourceHandleToken &token = *reinterpret_cast<ResourceHandleToken *>(&result.value);
    unsigned slot;
    if (free.empty()) {
        slot = streams.size();
        if (++generation_30 > 0xffff)
            generation_30 = 1;
        token.slot_00 = static_cast<unsigned short>(slot);
        token.generation_02 = static_cast<unsigned short>(generation_30);
        streams.push_back(new BgmStreamRuntime);
        generations.push_back(token.generation_02);
    } else {
        slot = free.back();
        if (++generation_30 > 0xffff)
            generation_30 = 1;
        token.slot_00 = static_cast<unsigned short>(slot);
        token.generation_02 = static_cast<unsigned short>(generation_30);
        free.pop_back();
        const unsigned generation = token.generation_02;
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
    generation_30 = 0;
}

} // namespace th105
