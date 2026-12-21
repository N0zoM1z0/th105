#include "battle/background/BackgroundDerived.hpp"
#include "battle/animation/SpriteTextureSetup.hpp"
#include "ui/design/DesignBaseLifetime.hpp"
#include "ui/scene/Title.hpp"
extern "C" __declspec(dllimport) int __cdecl wsprintfA(char *,const char *,...);
namespace th105 {
BG02::BG02() : BackgroundBase()
{
    initialize_common(2,0);
    detail_texture_handles.assign(48,0);
    { CEffectSprite fill; detail_sprites.assign(48,fill); }
    unsigned width,height;
    for(int i=0;i<16;++i) {
        char path[260];
        wsprintfA(path,"data/background/BG02/left/a%02d.bmp",i);
        detail_texture_handles[i*3] = g_title_resource_manager.load_texture(
            path, &width, &height);
        {
            const DesignTextureHandle &stored_handle = detail_texture_handles[i*3];
            CEffectSprite &sprite = detail_sprites[i*3];
            const DesignTextureHandle handle = stored_handle;
            sprite.set_texture_options(handle.value, 0, 0, width, height, 0, 0);
        }
        wsprintfA(path,"data/background/BG02/center/b%02d.bmp",i);
        detail_texture_handles[i*3+1] = g_title_resource_manager.load_texture(
            path, &width, &height);
        {
            const DesignTextureHandle &stored_handle = detail_texture_handles[i*3+1];
            CEffectSprite &sprite = detail_sprites[i*3+1];
            const DesignTextureHandle handle = stored_handle;
            sprite.set_texture_options(handle.value, 0, 0, width, height, 0, 0);
        }
        wsprintfA(path,"data/background/BG02/right/c%02d.bmp",i);
        detail_texture_handles[i*3+2] = g_title_resource_manager.load_texture(
            path, &width, &height);
        {
            const DesignTextureHandle &stored_handle = detail_texture_handles[i*3+2];
            CEffectSprite &sprite = detail_sprites[i*3+2];
            const DesignTextureHandle handle = stored_handle;
            sprite.set_texture_options(handle.value, 0, 0, width, height, 0, 0);
        }
    }
    animation_tick=0;
}
}
