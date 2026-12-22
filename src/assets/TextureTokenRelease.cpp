#include "assets/TextureTokenManager.hpp"
#include <string.h>

namespace th105 {

void TextureTokenManager::release(unsigned int packed_token)
{
    ResourceHandleToken token;
    memcpy(&token, &packed_token, sizeof token);
    EnterCriticalSection(&lock.native);
    if (generations[token.slot] == token.generation) {
        generations[token.slot] = 0;
        free_slots.push_back(token.slot);
    }
    LeaveCriticalSection(&lock.native);
}

} // namespace th105
