#include "engine/SceneBase.hpp"
#include "ui/design/Tile.hpp"
#include "ui/scene/Opening.hpp"
#include "ui/scene/Ending.hpp"
#include "ui/scene/LoadingWatch.hpp"
#include "ui/scene/Title.hpp"
#include "battle/animation/EffectSprite.hpp"
#include <deque>

namespace th105 {

Ending::~Ending()
{
    cluster.clear_timeline_content();
}
CLoadingWatch::~CLoadingWatch()
{
    g_title_resource_manager.release_title_resource_handle(texture.value);
}

} // namespace th105

Opening::~Opening()
{
    cluster.clear_timeline_content();
}
