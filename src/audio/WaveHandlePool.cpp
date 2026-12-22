#include "assets/TextureTokenManager.hpp"
#include <string.h>

using th105::ResourceHandleToken;
using th105::ScopedTextureManagerLock;

template<>
CDSBuffer **CHandleManager<CDSBuffer *>::acquire(ResourceHandleToken &token)
{
    ScopedTextureManagerLock scope(&critical);
    unsigned slot;
    if (free_slots.empty()) {
        slot = resources.size();
        if (++last_generation > 0xffff)
            last_generation = 1;
        token.slot = static_cast<unsigned short>(slot);
        token.generation = static_cast<unsigned short>(last_generation);
        CDSBuffer *buffer = 0;
        resources.push_back(buffer);
        slots.push_back(&resources.back());
        generations.push_back(token.generation);
    } else {
        slot = free_slots.back();
        if (++last_generation > 0xffff)
            last_generation = 1;
        token.slot = static_cast<unsigned short>(slot);
        token.generation = static_cast<unsigned short>(last_generation);
        free_slots.pop_back();
        const unsigned generation = token.generation;
        generations[slot] = generation;
    }
    return slots.at(slot);
}

template<>
CDSBuffer **CHandleManager<CDSBuffer *>::lookup_token(unsigned packed_token)
{
    ScopedTextureManagerLock scope(&critical);
    ResourceHandleToken token;
    memcpy(&token, &packed_token, sizeof token);
    if (generations.size() <= token.slot ||
        generations[token.slot] != token.generation)
        return 0;
    return slots.at(token.slot);
}

template<>
void CHandleManager<CDSBuffer *>::release(unsigned packed_token)
{
    ResourceHandleToken token;
    memcpy(&token, &packed_token, sizeof token);
    EnterCriticalSection(&critical.native);
    if (generations[token.slot] == token.generation) {
        generations[token.slot] = 0;
        free_slots.push_back(token.slot);
    }
    LeaveCriticalSection(&critical.native);
}
