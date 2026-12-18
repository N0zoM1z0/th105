// The loader needs the real reader/bitmap and token-manager CIL providers.
#include "ui/design/TextureHandleRuntime.cpp"
#include <string.h>

namespace th105 {

static __forceinline unsigned packed_resource_token(const ResourceHandleToken &token)
{
    unsigned packed;
    memcpy(&packed, &token, sizeof packed);
    return packed;
}

unsigned *TitleResourceManager::load_texture(unsigned *result,const char *path,
                                             unsigned *width,unsigned *height)
{
    ResourceHandleToken token;
    memset(&token, 0, sizeof token);
    IDirect3DTexture9 **cell = tokens.acquire(token);
    *cell = 0;
    if (TextureFileLoading::load(reinterpret_cast<DdsTexture9 **>(cell),path,width,height)<0) {
        tokens.release(packed_resource_token(token));
        *result = 0;
        return result;
    }
    *result = packed_resource_token(token);
    return result;
}
} // namespace th105
