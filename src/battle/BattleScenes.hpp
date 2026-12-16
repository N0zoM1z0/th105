#pragma once

#include "engine/SceneBase.hpp"

namespace th105 {

class CBattle : public IScene {
public:
    CBattle();
    virtual ~CBattle();

    virtual int update();
    virtual bool render();
    virtual void unknown_scene_method();
    virtual void on_scene_enter(int previous_scene);
    virtual void on_scene_exit(int next_scene);

protected:
    void *&battle_peer_08()
    {
        return *reinterpret_cast<void **>(
            reinterpret_cast<unsigned char *>(this) + 0x08);
    }
};

class CBattleSV : public CBattle {
public:
    CBattleSV();
    virtual int update();
    virtual void on_scene_enter(int previous_scene);
};

class CBattleCL : public CBattle {
public:
    CBattleCL();
    virtual int update();
    virtual void on_scene_enter(int previous_scene);
};

class CBattleWatch : public CBattle {
public:
    CBattleWatch();
    virtual int update();
    virtual void on_scene_enter(int previous_scene);
};

} // namespace th105
