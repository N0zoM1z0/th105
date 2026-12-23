#include "engine/D3DTextureQuery.hpp"
#include "ui/scene/Title.hpp"

namespace th105 {

void TitleResourceManager::get_texture_size(unsigned int handle, unsigned int *width,
                                            unsigned int *height)
{
    if (handle == 0) {
        *width = 256;
        *height = 256;
        return;
    }

    EnterCriticalSection(&g_d3d_backend.native.native);
    D3DTexture9 *const texture = static_cast<D3DTexture9 *>(*lookup_token(handle));
    D3DSurface9 *surface;
    texture->GetSurfaceLevel(0, &surface);
    D3DSurfaceDescription32 description;
    surface->GetDesc(&description);
    *width = description.width;
    *height = description.height;
    surface->Release();
    LeaveCriticalSection(&g_d3d_backend.native.native);
}

} // namespace th105
