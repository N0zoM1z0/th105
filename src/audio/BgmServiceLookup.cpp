#include "audio/BgmService.hpp"
#include "assets/ResourceHandleManager.hpp"
#include <cstring>

namespace th105 {
struct BgmLoadLookupLock {
    CriticalSectionWrapper *lock;
    BgmLoadLookupLock(CriticalSectionWrapper *p):lock(p) { EnterCriticalSection(&lock->critical_section_04); }
    ~BgmLoadLookupLock() { LeaveCriticalSection(&lock->critical_section_04); }
};
BgmStreamRuntime *BgmLoadManagerView::lookup(unsigned handle)
{
    BgmLoadLookupLock guard(&lock_34);
    ResourceHandleToken token;
    memcpy(&token, &handle, sizeof(token));
    if (generations.size() <= token.slot_00 || generations[token.slot_00] != token.generation_02) return 0;
    return streams.at(token.slot_00);
}
} // namespace th105
