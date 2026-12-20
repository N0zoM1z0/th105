#include "battle/background/BackgroundDerived.hpp"
#include "battle/animation/SpriteTextureSetup.hpp"
#include "ui/design/DesignBaseLifetime.hpp"
#include "ui/scene/Title.hpp"

namespace th105 {
static const char bg04_cloud2_path[]="data/background/BG04/cloud2.bmp";
BG04::BG04() : BackgroundBase()
{
    initialize_common(4,0);
    handles_b.assign(1,0);
    sprites_b.assign(1,CEffectSprite());
    unsigned width,height;
    handles_b[0] = g_title_resource_manager.load_texture(
        bg04_cloud2_path, &width, &height);
    sprites_b[0].set_texture_options(handles_b[0].value,0,0,640,192,320,80);
    state_64=0;
}
}
