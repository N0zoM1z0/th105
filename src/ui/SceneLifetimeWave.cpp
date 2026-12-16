#include "engine/SceneBase.hpp"
#include "ui/Tile.hpp"
#include "ui/Opening.hpp"
#include "ui/Ending.hpp"
#include "ui/LoadingWatch.hpp"
#include "ui/Title.hpp"
#include "battle/EffectSprite.hpp"
#include <deque>

namespace th105 {

Ending::~Ending() { cluster_04.cleanup_452e60(); }
CLoadingWatch::~CLoadingWatch()
{
    g_title_resource_manager.release_title_resource_handle(texture_04.value);
}

} // namespace th105

Opening::~Opening()
{
    cluster_08.cleanup_452e60();
}
