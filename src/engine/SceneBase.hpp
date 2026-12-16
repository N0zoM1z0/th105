#pragma once

#include "platform/ApplicationState.hpp"

namespace th105 {
class IScene {
public:
    virtual ~IScene()
    {
    }

    virtual int update() = 0;
    virtual bool render() = 0;
    virtual void unknown_scene_method() {}
    virtual void on_scene_enter(int previous_scene) {}
    virtual void on_scene_exit(int next_scene) {}
};

class CSceneBase : public IScene {
public:
    CSceneBase() : fade_04(g_application_state.fade_078) {}

    int advance_battle_setup_state();
    int map_battle_setup_state_to_scene();

    CFade *fade_04;
};

} // namespace th105
