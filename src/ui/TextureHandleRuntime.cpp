#pragma once

// Genuine C++ texture-handle providers for the real CDesignBase cleanup context.
// Release404D70 is canonical115 here; other providers get no inherited credit.
#include "ui/Title.hpp"
#include "engine/D3DBackend.hpp"
#include "assets/TextureTokenRelease.cpp"

namespace th105 {
extern void *g_title_texture_cache_host;

unsigned char TitleResourceManager::release_title_resource_handle(DesignTextureHandle handle)
{
    if (handle == 0)
        return 0;
    for (int stage = 0; stage < 8; ++stage) {
        if (cached_handles_64[stage] == handle) {
            static_cast<D3DDevice9 *>(g_title_texture_cache_host)->SetTexture(stage, 0);
            cached_handles_64[stage] = 0;
        }
    }
    void **texture = lookup_token(handle);
    if (*texture != 0) {
        static_cast<D3DUnknown *>(*texture)->Release();
        *texture = 0;
    }
    tokens_00.release(handle);
    return 1;
}

void **CHandleManager4::lookup_token(unsigned int packed_token)
{
    ScopedTextureTokenLock scope(&tokens_00.lock_48);
    ResourceHandleToken token;
    memcpy(&token, &packed_token, sizeof token);
    if (tokens_00.generations_28.size() <= token.slot_00
        || tokens_00.generations_28[token.slot_00] != token.generation_02)
        return 0;
    return tokens_00.slots_18.at(token.slot_00);
}
} // namespace th105
