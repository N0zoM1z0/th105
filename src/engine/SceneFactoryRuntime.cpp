#include "SceneManager.hpp"
#include "battle/BattleScenes.hpp"
#include "ui/scene/TitleScene.hpp"
#include "ui/scene/Opening.hpp"
#include "ui/scene/Ending.hpp"
#include "ui/scene/Logo.hpp"
#include "ui/scene/LoadingScene.hpp"
#include "ui/scene/LoadingWatch.hpp"
#include "ui/select/SelectNetworkScenes.hpp"

namespace th105 {

struct CSelectScenario { unsigned char bytes[0x3EC]; CSelectScenario(); };

} // namespace th105

void *CSceneManager::create_scene(int scene)
{
    using namespace th105;
    switch (scene) {
    case 0: return new CLogo;
    case 1: return new Opening;
    case 6: return new CLoading;
    case 2: return new CTitle;
    case 3: return new CSelect;
    case 16: return new CSelectScenario;
    case 5: return new CBattle;
    case 20: return new Ending;
    case 8: return new CSelectSV;
    case 10: return new CLoadingSV;
    case 13: return new CBattleSV;
    case 9: return new CSelectCL;
    case 11: return new CLoadingCL;
    case 14: return new CBattleCL;
    case 12: return new CLoadingWatch;
    case 15: return new CBattleWatch;
    default: return 0;
    }
}
