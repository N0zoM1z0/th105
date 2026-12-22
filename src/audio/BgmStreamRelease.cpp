#include "audio/BgmService.hpp"
#include "assets/ResourceHandleManager.hpp"
#include <cstring>

namespace th105 {

void BgmStreamManager::release(unsigned handle)
{
    EnterCriticalSection(&lock.native);
    __declspec(align(8)) ResourceHandleToken token;
    memcpy(&token, &handle, sizeof(token));
    unsigned short slot = token.slot;
    if (generations[slot] == token.generation) {
        generations[slot] = 0;
        streams.at(slot)->~BgmStreamRuntime();
        free.push_back(slot);
    }
    LeaveCriticalSection(&lock.native);
}

} // namespace th105
