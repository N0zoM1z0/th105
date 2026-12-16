#include "engine/SceneBase.hpp"
#include "ui/Tile.hpp"
#include "ui/Opening.hpp"
#include "ui/LoadingWatch.hpp"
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

EndingLifetimeView::~EndingLifetimeView() { cluster_04.cleanup(); }
CLoadingWatch::~CLoadingWatch()
{
    g_title_resource_manager.release_title_resource_handle(texture_04.value);
}

typedef char Ending_alpha_off[offsetof(EndingLifetimeView,alpha_97)==0x97?1:-1];

} // namespace th105

Opening::~Opening()
{
    cluster_08.cleanup_452e60();
}
