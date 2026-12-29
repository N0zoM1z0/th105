#pragma once

#include "engine/SceneBase.hpp"
#include <stddef.h>

class CInputManagerEx;

namespace th105 {

class CBattle : public IScene {
public:
    CBattle();
    virtual ~CBattle();

    virtual int update();
    virtual bool render();
    virtual void on_scene_exit(int next_scene);

    unsigned unused_value;
};

class CBattleSV : public CBattle {
public:
    CBattleSV();
    virtual int update();
    virtual void on_scene_enter(int previous_scene);

    // The local player's input, read raw each frame.
    CInputManagerEx *local_input;
};

class CBattleCL : public CBattle {
public:
    CBattleCL();
    virtual int update();
    virtual void on_scene_enter(int previous_scene);

    CInputManagerEx *local_input;
};

class CBattleWatch : public CBattle {
public:
    CBattleWatch();
    virtual int update();
    virtual void on_scene_enter(int previous_scene);
};

typedef char BattleSceneSize[sizeof(CBattle) == 0x08 ? 1 : -1];
typedef char BattleWatchSize[sizeof(CBattleWatch) == 0x08 ? 1 : -1];
typedef char BattleServerSize[sizeof(CBattleSV) == 0x0c ? 1 : -1];
typedef char BattleClientSize[sizeof(CBattleCL) == 0x0c ? 1 : -1];
typedef char BattleServerPeer[offsetof(CBattleSV, local_input) == 0x08 ? 1 : -1];
typedef char BattleClientPeer[offsetof(CBattleCL, local_input) == 0x08 ? 1 : -1];

} // namespace th105
