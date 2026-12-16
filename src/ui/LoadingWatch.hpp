#pragma once

#include "engine/SceneBase.hpp"
#include "engine/Sprite.hpp"

namespace th105 {

class CLoadingWatch : public IScene {
public:
    CLoadingWatch();
    virtual ~CLoadingWatch();
    virtual int update();
    virtual bool render();
    virtual void on_scene_enter(int previous_scene);

    DesignTextureHandle texture_04;
    CSprite sprite_08;
    unsigned short timer_9c;
    int state_a0;
};

typedef char LoadingWatchSize[sizeof(CLoadingWatch) == 0xa4 ? 1 : -1];
typedef char LoadingWatchSprite[offsetof(CLoadingWatch, sprite_08) == 0x08 ? 1 : -1];
typedef char LoadingWatchTimer[offsetof(CLoadingWatch, timer_9c) == 0x9c ? 1 : -1];
typedef char LoadingWatchState[offsetof(CLoadingWatch, state_a0) == 0xa0 ? 1 : -1];

} // namespace th105
