#pragma once

#include "assets/TextureTokenManager.hpp"
#include <string.h>
#include "engine/ScopedCriticalSection.hpp"

using th105::ResourceHandleToken;

template <>
IDirect3DTexture9 **CHandleManager<IDirect3DTexture9 *>::acquire(ResourceHandleToken &token)
{
    th105::ScopedCriticalSection scope(&critical);
    unsigned slot;
    if (free_slots.empty()) {
        slot = resources.size();
        if (++last_generation > 0xffff)
            last_generation = 1;
        token.slot = slot;
        token.generation = last_generation;
        IDirect3DTexture9 *texture = 0;
        resources.push_back(texture);
        slots.push_back(&resources.back());
        generations.push_back(token.generation);
    } else {
        slot = free_slots.back();
        if (++last_generation > 0xffff)
            last_generation = 1;
        token.slot = slot;
        token.generation = last_generation;
        free_slots.pop_back();
        const unsigned generation = token.generation;
        generations[slot] = generation;
    }
    return slots.at(slot);
}

template <> void CHandleManager<IDirect3DTexture9 *>::release(unsigned int packed_token)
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
