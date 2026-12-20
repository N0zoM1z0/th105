#include "audio/BgmService.hpp"
#include "assets/ResourceHandleManager.hpp"
#include <cstring>

namespace th105 {

void BgmStreamManager::release(unsigned handle)
{
    EnterCriticalSection(&lock_34.critical_section_04);
    __declspec(align(8)) ResourceHandleToken token;
    memcpy(&token, &handle, sizeof(token));
    unsigned short slot = token.slot_00;
    if (generations[slot] == token.generation_02) {
        generations[slot] = 0;
        streams.at(slot)->~BgmStreamRuntime();
        free.push_back(slot);
    }
    LeaveCriticalSection(&lock_34.critical_section_04);
}

} // namespace th105
