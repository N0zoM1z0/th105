#pragma once

#include "engine/SceneBase.hpp"
#include "ui/scene/SceneRenderClusterRuntime.hpp"

// The 0x006C0798 vtable and RTTI name identify the global Opening class.
class Opening : public th105::CSceneBase {
public:
    Opening();
    virtual ~Opening();
    virtual int update();
    virtual bool render();

    th105::SceneRenderCluster cluster;
    unsigned char active;
};

typedef char OpeningClusterOffset[offsetof(Opening, cluster) == 0x08 ? 1 : -1];
typedef char OpeningActiveOffset[offsetof(Opening, active) == 0x9c ? 1 : -1];
typedef char OpeningExtent[sizeof(Opening) == 0xa0 ? 1 : -1];
