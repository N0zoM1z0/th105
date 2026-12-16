#pragma once

#include "assets/TextureTokenManager.hpp"
#include <string.h>

using th105::ResourceHandleToken;
using th105::ScopedTextureManagerLock;

template<>
IDirect3DTexture9 **CHandleManager<IDirect3DTexture9 *>::acquire(ResourceHandleToken &token)
{
    ScopedTextureManagerLock scope(&critical_48);
    unsigned slot;
    if (free_slots_38.empty()) {
        slot = resources_04.size();
        if (++generation_44 > 0xffff)
            generation_44 = 1;
        token.slot_00 = static_cast<unsigned short>(slot);
        token.generation_02 = static_cast<unsigned short>(generation_44);
        IDirect3DTexture9 *texture = 0;
        resources_04.push_back(texture);
        slots_18.push_back(&resources_04.back());
        generations_28.push_back(token.generation_02);
    } else {
        slot = free_slots_38.back();
        if (++generation_44 > 0xffff)
            generation_44 = 1;
        token.slot_00 = static_cast<unsigned short>(slot);
        token.generation_02 = static_cast<unsigned short>(generation_44);
        free_slots_38.pop_back();
        const unsigned generation = token.generation_02;
        generations_28[slot] = generation;
    }
    return slots_18.at(slot);
}

template<>
void CHandleManager<IDirect3DTexture9 *>::release(unsigned int packed_token)
{
    ResourceHandleToken token;
    memcpy(&token, &packed_token, sizeof token);
    EnterCriticalSection(&critical_48.critical_section_04);
    if (generations_28[token.slot_00] == token.generation_02) {
        generations_28[token.slot_00] = 0;
        free_slots_38.push_back(token.slot_00);
    }
    LeaveCriticalSection(&critical_48.critical_section_04);
}
