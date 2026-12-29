#include "audio/BgmService.hpp"
#include "assets/ResourceHandleManager.hpp"
#include <cstring>
#include "engine/ScopedCriticalSection.hpp"

namespace th105 {
BgmStream *BgmStreamManager::lookup(unsigned handle)
{
    ScopedCriticalSection guard(&lock);
    ResourceHandleToken token;
    memcpy(&token, &handle, sizeof(token));
    if (generations.size() <= token.slot || generations[token.slot] != token.generation)
        return 0;
    return streams.at(token.slot);
}
} // namespace th105
