#include "battle/background/BackgroundDerived.hpp"
#include "battle/animation/EffectSprite.hpp"
#include "ui/scene/Title.hpp"
#include "ui/design/DesignBaseLifetime.hpp"
namespace th105 {
BG16::BG16() : BackgroundBase()
{
    initialize_common(16, 0);
    detail_texture_handles.assign(4, 0);
    {
        CEffectSprite fill;
        detail_sprites.assign(4, fill);
    }
    unsigned width, height;
    detail_texture_handles[0] =
        g_title_resource_manager.load_texture("data/background/BG16/0001.bmp", &width, &height);
    detail_sprites[0].set_texture_options(detail_texture_handles[0].value, 0, 0, width, height, 128,
                                          128);
    detail_texture_handles[1] =
        g_title_resource_manager.load_texture("data/background/BG16/0002.bmp", &width, &height);
    detail_sprites[1].set_texture_options(detail_texture_handles[1].value, 0, 0, width, height, 128,
                                          128);
    detail_texture_handles[2] =
        g_title_resource_manager.load_texture("data/background/BG16/0003.bmp", &width, &height);
    detail_sprites[2].set_texture_options(detail_texture_handles[2].value, 0, 0, width, height, 0,
                                          64);
    detail_texture_handles[3] =
        g_title_resource_manager.load_texture("data/background/BG16/0004.bmp", &width, &height);
    detail_sprites[3].set_texture_options(detail_texture_handles[3].value, 0, 0, width, height, 32,
                                          32);
    animation_tick = 0;
}
}
