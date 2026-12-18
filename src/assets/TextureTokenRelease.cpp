#include "assets/TextureTokenManager.hpp"
#include <string.h>

namespace th105 {

void TextureTokenManager::release(unsigned int packed_token)
{
    ResourceHandleToken token;
    memcpy(&token, &packed_token, sizeof token);
    EnterCriticalSection(&lock_48.critical_section_04);
    if (generations[token.slot_00] == token.generation_02) {
        generations[token.slot_00] = 0;
        free_slots.push_back(token.slot_00);
    }
    LeaveCriticalSection(&lock_48.critical_section_04);
}

} // namespace th105
