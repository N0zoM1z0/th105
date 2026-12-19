// JP1.06a CDesignGage rendering and CDesignSprite scale entry40AEE0.
// Complete canonical matches.
#include <stddef.h>
#include "DesignObjects.hpp"
void CDesignSprite::set_render_parameters(unsigned, unsigned, float scale)
{
    sprite_18.scale_x = scale;
    sprite_18.scale_y = scale;
}

void CDesignGage::render()
{
    if (enabled)
        gage_18.render(position_x + origin_x, position_y + origin_y);
}
void CDesignGage::render_offset(float x, float y)
{
    if (enabled)
        gage_18.render(position_x + origin_x + x, position_y + origin_y + y);
}
void CDesignSprite::render()
{
    if (enabled)
        sprite_18.render(position_x + origin_x, position_y + origin_y);
}
void CDesignSprite::render_offset(float x, float y)
{
    if (enabled)
        sprite_18.render(position_x + origin_x + x, position_y + origin_y + y);
}
typedef char ColorViewSize[sizeof(IColor) == 4 ? 1 : -1];
typedef char GageMemberSize[sizeof(CGage) == 0xa4 ? 1 : -1];
typedef char DesignBaseSize[sizeof(CDesignObjectBase) == 0x18 ? 1 : -1];
typedef char DesignGageSize[sizeof(CDesignGage) == 0xbc ? 1 : -1];
typedef char GageMemberOffset[offsetof(CDesignGage, gage_18) == 0x18 ? 1 : -1];
typedef char BaseXOffset[offsetof(CDesignObjectBase, origin_x) == 4 ? 1 : -1];
typedef char BaseYOffset[offsetof(CDesignObjectBase, origin_y) == 8 ? 1 : -1];
typedef char XOffset[offsetof(CDesignObjectBase, position_x) == 0xc ? 1 : -1];
typedef char YOffset[offsetof(CDesignObjectBase, position_y) == 0x10 ? 1 : -1];
typedef char EnabledOffset[offsetof(CDesignObjectBase, enabled) == 0x14 ? 1 : -1];
typedef char DesignSpriteSize[sizeof(CDesignSprite) == 0xac ? 1 : -1];
typedef char DesignSpriteMemberOffset[offsetof(CDesignSprite, sprite_18) == 0x18 ? 1 : -1];
typedef char SpriteScaleXOffset[offsetof(CSprite, scale_x) == 0x88 ? 1 : -1];
typedef char SpriteScaleYOffset[offsetof(CSprite, scale_y) == 0x8c ? 1 : -1];
