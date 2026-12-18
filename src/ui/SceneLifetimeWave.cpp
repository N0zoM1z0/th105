#include "engine/SceneBase.hpp"
#include "ui/Tile.hpp"
#include "ui/Opening.hpp"
#include "ui/Ending.hpp"
#include "ui/LoadingWatch.hpp"
#include "ui/Title.hpp"
#include "battle/animation/EffectSprite.hpp"
#include <deque>

namespace th105 {

Ending::~Ending() { cluster.cleanup_452e60(); }
CLoadingWatch::~CLoadingWatch()
{
    g_title_resource_manager.release_title_resource_handle(texture.value);
}

} // namespace th105

Opening::~Opening()
{
    cluster.cleanup_452e60();
}
