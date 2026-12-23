#include "assets/TextureTokenManager.hpp"
#include <string.h>
#include "engine/ScopedCriticalSection.hpp"

namespace th105 {

void **TextureHandleManager::lookup_token(unsigned int packed_token)
{
    ScopedCriticalSection scope(&tokens.critical);
    ResourceHandleToken token;
    memcpy(&token, &packed_token, sizeof token);
    if (tokens.generations.size() <= token.slot
        || tokens.generations[token.slot] != token.generation)
        return 0;
    return reinterpret_cast<void **>(tokens.slots.at(token.slot));
}

} // namespace th105
