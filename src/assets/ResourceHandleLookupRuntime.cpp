#include "assets/TextureTokenManager.hpp"
#include <string.h>

namespace th105 {

void **CHandleManager4::lookup_token(unsigned int packed_token)
{
    ScopedTextureManagerLock scope(&tokens.critical);
    ResourceHandleToken token;
    memcpy(&token, &packed_token, sizeof token);
    if (tokens.generations.size() <= token.slot_00
        || tokens.generations[token.slot_00] != token.generation_02)
        return 0;
    return reinterpret_cast<void **>(tokens.slots.at(token.slot_00));
}

} // namespace th105
