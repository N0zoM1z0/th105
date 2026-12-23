#include "audio/BgmService.hpp"
#include "assets/ResourceHandleManager.hpp"
#include <cstring>

namespace th105 {
struct BgmLoadLookupLock {
    CCriticalSection *lock;
    BgmLoadLookupLock(CCriticalSection *section):lock(section) { EnterCriticalSection(&lock->native); }
    ~BgmLoadLookupLock() { LeaveCriticalSection(&lock->native); }
};
BgmStreamRuntime *BgmStreamManager::lookup(unsigned handle)
{
    BgmLoadLookupLock guard(&lock);
    ResourceHandleToken token;
    memcpy(&token, &handle, sizeof(token));
    if (generations.size() <= token.slot || generations[token.slot] != token.generation) return 0;
    return streams.at(token.slot);
}
} // namespace th105
