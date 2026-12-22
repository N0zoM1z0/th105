#pragma once

#include "engine/SceneBase.hpp"
#include "engine/Sprite.hpp"
#include "engine/TextureHandleValue.hpp"
#include "ui/design/Tile.hpp"

class CLogo : public IScene {
public:
    CLogo();
    virtual ~CLogo();
    virtual int update();
    virtual bool render();

private:
    th105::DesignTextureHandle texture;
    CEffectSprite sprite;
    CTile tile;
    int frame;
};

typedef char LogoExtent[sizeof(CLogo) == 0x198 ? 1 : -1];
