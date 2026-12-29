#include "audio/BgmService.hpp"
#include "assets/ResourceHandleManager.hpp"
#include <new>
#include "engine/ScopedCriticalSection.hpp"

namespace th105 {

BgmStream *BgmStreamManager::acquire(BgmHandleResult &result)
{
    ScopedCriticalSection guard(&lock);
    ResourceHandleToken &token = *reinterpret_cast<ResourceHandleToken *>(&result.value);
    unsigned slot;
    if (free.empty()) {
        slot = streams.size();
        if (++last_generation > 0xffff)
            last_generation = 1;
        token.slot = slot;
        token.generation = last_generation;
        streams.push_back(new BgmStream);
        generations.push_back(token.generation);
    } else {
        slot = free.back();
        if (++last_generation > 0xffff)
            last_generation = 1;
        token.slot = slot;
        token.generation = last_generation;
        free.pop_back();
        const unsigned generation = token.generation;
        generations[slot] = generation;
        BgmStream *stream = streams.at(slot);
        if (stream)
            new (stream) BgmStream;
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
