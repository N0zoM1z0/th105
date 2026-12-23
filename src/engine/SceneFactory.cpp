#include "engine/SceneIds.hpp"
#include "SceneManager.hpp"
#include "battle/BattleScenes.hpp"
#include "ui/scene/TitleScene.hpp"
#include "ui/scene/Opening.hpp"
#include "ui/scene/Ending.hpp"
#include "ui/scene/Logo.hpp"
#include "ui/scene/LoadingScene.hpp"
#include "ui/scene/LoadingWatch.hpp"
#include "ui/select/SelectNetworkScenes.hpp"
#include "ui/select/SelectScenario.hpp"

IScene *CSceneManager::create_scene(int scene)
{
    using namespace th105;
    switch (scene) {
    case SceneLogo:
        return new CLogo;
    case SceneOpening:
        return new Opening;
    case SceneLoading:
        return new CLoading;
    case SceneTitle:
        return new CTitle;
    case SceneSelect:
        return new CSelect;
    case SceneSelectScenario:
        return new CSelectScenario;
    case SceneBattle:
        return new CBattle;
    case SceneEnding:
        return new Ending;
    case SceneSelectSV:
        return new CSelectSV;
    case SceneLoadingSV:
        return new CLoadingSV;
    case SceneBattleSV:
        return new CBattleSV;
    case SceneSelectCL:
        return new CSelectCL;
    case SceneLoadingCL:
        return new CLoadingCL;
    case SceneBattleCL:
        return new CBattleCL;
    case SceneLoadingWatch:
        return new CLoadingWatch;
    case SceneBattleWatch:
        return new CBattleWatch;
    default:
        return 0;
    }
}
