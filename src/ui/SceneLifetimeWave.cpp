#include "engine/SceneBase.hpp"
#include "ui/Tile.hpp"
#include "ui/Opening.hpp"
#include "ui/Title.hpp"
#include "battle/EffectSprite.hpp"
#include <deque>

namespace th105 {

struct SceneRenderCluster93 {
    unsigned char bytes_00[0x93];
    ~SceneRenderCluster93();
    void cleanup();
};

typedef char SceneRenderCluster93_size[sizeof(SceneRenderCluster93)==0x93?1:-1];

class EndingLifetimeView : public IScene {
public:
    virtual ~EndingLifetimeView();
    SceneRenderCluster93 cluster_04;
    unsigned char alpha_97;
};

class CLoadingWatchLifetimeView : public IScene {
public:
    virtual ~CLoadingWatchLifetimeView();
    unsigned texture_04;
    CSprite sprite_08;
    unsigned short timer_9c;
    unsigned char reserved_9e[2];
    int state_a0;
};

EndingLifetimeView::~EndingLifetimeView() { cluster_04.cleanup(); }
CLoadingWatchLifetimeView::~CLoadingWatchLifetimeView() { g_title_resource_manager.release_title_resource_handle(texture_04); }

typedef char Ending_alpha_off[offsetof(EndingLifetimeView,alpha_97)==0x97?1:-1];
typedef char Watch_timer_off[offsetof(CLoadingWatchLifetimeView,timer_9c)==0x9c?1:-1];

} // namespace th105

Opening::~Opening()
{
    cluster_08.cleanup_452e60();
}
