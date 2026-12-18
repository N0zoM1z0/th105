#pragma once

#include "platform/ApplicationState.hpp"

struct IScene {
    virtual ~IScene()
    {
    }

    virtual int update() = 0;
    virtual bool render() = 0;
    virtual void unknown_scene_method() {}
    virtual void on_scene_enter(int previous_scene) {}
    virtual void on_scene_exit(int next_scene) {}
};

namespace th105 {
class CSceneBase : public IScene {
public:
    CSceneBase() : fade(g_application_state.fade) {}

    CFade *fade;
};

} // namespace th105
