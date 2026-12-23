// 0x00404DF0: binds a texture to a device stage.
#include "engine/D3DBackend.hpp"
#include "ui/scene/Title.hpp"

namespace th105 {
// The device is the +0x20 member of the D3D backend.
void TitleResourceManager::bind_texture(DesignTextureHandle handle, int stage)
{
    if (handle == 0) {
        g_d3d_backend.device->SetTexture(stage, 0);
        cached_handles[stage] = 0;
    } else if (handle != cached_handles[stage]) {
        g_d3d_backend.device->SetTexture(
            stage, *lookup_token(handle.value));
        cached_handles[stage] = handle;
    }
}
typedef char TextureCacheOffset[
    offsetof(TextureHandleManager, cached_handles) == 0x64 ? 1 : -1];
} // namespace th105
