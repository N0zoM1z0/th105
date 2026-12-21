#pragma once

#include "platform/ApplicationStartupOptions.hpp"
#include "platform/BattleThreadHandle.hpp"
#include "engine/CriticalSectionWrapper.hpp"
#include <list>

class CSceneManager;
class CFade;
struct IScene;

namespace th105 {
using ::IScene;
using ::CSceneManager;

// Native application singleton at 702820. Its shutdown method is separate
// from the automatic member destruction registered with the CRT.
struct ApplicationState {
    ApplicationState();
    bool initialize(const ApplicationStartupOptions *options);
    void run();
    void shutdown();

    void *window_00, *instance_04;
    ApplicationStartupOptions options_08;
    int control_fps, control_count;
    unsigned long timestamp;
    int render_fps, present_fps, render_count, present_count;
    bool running;
    BattleThreadHandle control, graphics;
    void *graphics_wake_event;
    BattleThreadHandle scene_creation, scene_disposal;
    CSceneManager *manager;
    CFade *fade;
    IScene *active_scene, *pending_scene;
    std::list<IScene *> retired_scenes;
    void *scene_disposal_event;
    CriticalSectionWrapper scene_lock;
    int requested_scene_id, active_scene_id;
};

extern ApplicationState g_application_state;

typedef char ApplicationStateSize[sizeof(ApplicationState) == 0xb8 ? 1 : -1];
typedef char ApplicationStateOptions[offsetof(ApplicationState, options_08) == 8 ? 1 : -1];
typedef char ApplicationStateThreads[offsetof(ApplicationState, control) == 0x50 ? 1 : -1];
typedef char ApplicationStateFade[offsetof(ApplicationState, fade) == 0x78 ? 1 : -1];
typedef char ApplicationStateList[offsetof(ApplicationState, retired_scenes) == 0x84 ? 1 : -1];
typedef char ApplicationStateLock[offsetof(ApplicationState, scene_lock) == 0x94 ? 1 : -1];
} // namespace th105
