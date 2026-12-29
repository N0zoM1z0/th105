#pragma once

#include "engine/SceneBase.hpp"
#include "engine/Sprite.hpp"
#include <deque>
#include <stddef.h>

class CLoading : public IScene {
public:
    CLoading();
    virtual ~CLoading();
    virtual int update();
    virtual bool render();

    th105::DesignTextureHandle texture;
    CSprite sprite;
    unsigned char unused_before_queue[8];
    std::deque<unsigned char> queue;
    unsigned short frame;
};

class CLoadingSV : public CLoading {
public:
    CLoadingSV();
    virtual int update();
};

class CLoadingCL : public CLoading {
public:
    CLoadingCL();
    virtual int update();
};

typedef char LoadingQueueOffset[offsetof(CLoading, queue) == 0xa4 ? 1 : -1];
typedef char LoadingTimerOffset[offsetof(CLoading, frame) == 0xb8 ? 1 : -1];
typedef char LoadingExtent[sizeof(CLoading) == 0xbc ? 1 : -1];
typedef char LoadingServerExtent[sizeof(CLoadingSV) == sizeof(CLoading) ? 1 : -1];
typedef char LoadingClientExtent[sizeof(CLoadingCL) == sizeof(CLoading) ? 1 : -1];
