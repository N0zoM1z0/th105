#pragma once

// Genuine C++ texture-handle providers for the real CDesignBase cleanup context.
// Release404D70 is canonical115 here; other providers get no inherited credit.
#include "ui/scene/Title.hpp"
#include "engine/D3DBackend.hpp"
#include "assets/TextureManagerTokens.cpp"

namespace th105 {

unsigned char TitleResourceManager::release_title_resource_handle(DesignTextureHandle handle)
{
    if (handle == 0)
        return 0;
    for (int stage = 0; stage < 8; ++stage) {
        if (cached_handles[stage] == handle) {
            g_d3d_backend.device_020->SetTexture(stage, 0);
            cached_handles[stage] = 0;
        }
    }
    void **texture = lookup_token(handle);
    if (*texture != 0) {
        static_cast<D3DUnknown *>(*texture)->Release();
        *texture = 0;
    }
    tokens.release(handle);
    return 1;
}

unsigned char TitleResourceManager::release_title_resource_handle(unsigned int handle)
{
    return release_title_resource_handle(DesignTextureHandle(handle));
}

} // namespace th105

#include "assets/ResourceHandleLookupRuntime.cpp"
