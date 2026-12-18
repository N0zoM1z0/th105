#include "battle/background/BackgroundDerived.hpp"
#include "battle/animation/SpriteTextureSetup.hpp"
#include "ui/scene/Title.hpp"
#include "ui/design/DesignBaseLifetime.hpp"
namespace th105 {
BG16::BG16() : BackgroundBase()
{
    initialize_common(16,0);
    handles_b.assign(4,0);
    { CEffectSprite fill; sprites_b.assign(4,fill); }
    unsigned width,height;
    {
        unsigned result;
        handles_b[0].value = *g_title_resource_manager.load_texture(
            &result, "data/background/BG16/0001.bmp", &width, &height);
    }
    sprites_b[0].set_texture_options(handles_b[0].value,0,0,width,height,128,128);
    {
        unsigned result;
        handles_b[1].value = *g_title_resource_manager.load_texture(
            &result, "data/background/BG16/0002.bmp", &width, &height);
    }
    sprites_b[1].set_texture_options(handles_b[1].value,0,0,width,height,128,128);
    {
        unsigned result;
        handles_b[2].value = *g_title_resource_manager.load_texture(
            &result, "data/background/BG16/0003.bmp", &width, &height);
    }
    sprites_b[2].set_texture_options(handles_b[2].value,0,0,width,height,0,64);
    {
        unsigned result;
        handles_b[3].value = *g_title_resource_manager.load_texture(
            &result, "data/background/BG16/0004.bmp", &width, &height);
    }
    sprites_b[3].set_texture_options(handles_b[3].value,0,0,width,height,32,32);
    state_64=0;
}
}
