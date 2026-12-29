#include "ui/scene/SceneTransitionState.hpp"
#include "BattleScenes.hpp"
#include "ui/scene/AsyncSceneLoad.hpp"

namespace th105 {

CBattle::CBattle()
{
}

CBattle::~CBattle()
{
    start_async_engine_scene_load(SceneLoadBattleRelease);
}

} // namespace th105
