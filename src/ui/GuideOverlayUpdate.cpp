#include "../battle/animation/EffectSprite.hpp"
#include "GuideOverlay.hpp"
namespace th105 {

void GuideOverlay::update()
{
    scroll += 0.5;
    if(scroll>wrap_width)scroll-=wrap_width;
    if(visible) {
        if(alpha>=255)return;
        sprite_08.set_color((static_cast<unsigned>(alpha+=15)<<24)|0xffffff);
    } else {
        if(alpha==0)return;
        sprite_08.set_color((static_cast<unsigned>(alpha-=15)<<24)|0xffffff);
    }
}
}
