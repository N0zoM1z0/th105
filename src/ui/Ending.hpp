#pragma once

#include "engine/SceneBase.hpp"
#include "ui/SceneRenderClusterRuntime.hpp"

namespace th105 {

class Ending : public IScene {
public:
    Ending();
    virtual ~Ending();
    virtual int update();
    virtual bool render();
    virtual void on_scene_enter(int previous_scene);
    // 1.06a shares CSelectScenario's slot +0x14 body at 0x0041FB70.
    virtual void on_scene_exit(int next_scene);

    SceneRenderCluster cluster_04;
};

typedef char EndingSize[sizeof(Ending) == 0x98 ? 1 : -1];
typedef char EndingClusterOffset[offsetof(Ending, cluster_04) == 4 ? 1 : -1];

} // namespace th105
