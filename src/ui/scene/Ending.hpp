#pragma once

#include "engine/SceneBase.hpp"
#include "ui/scene/SceneTimelinePlayer.hpp"

namespace th105 {

class Ending : public IScene {
public:
    Ending();
    virtual ~Ending();
    virtual int update();
    virtual bool render();
    virtual void on_scene_enter(int previous_scene);
    // CSelectScenario's slot +0x14 body (0x0041FB70) is shared.
    virtual void on_scene_exit(int next_scene);

    SceneTimelinePlayer cluster;
};

typedef char EndingSize[sizeof(Ending) == 0x98 ? 1 : -1];
typedef char EndingClusterOffset[offsetof(Ending, cluster) == 4 ? 1 : -1];

} // namespace th105
