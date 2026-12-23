#include "engine/SceneIds.hpp"
#include "ui/select/SelectNetworkScenes.hpp"
#include "ui/scene/LoadingScene.hpp"

namespace th105 {
CSelectSV::CSelectSV()
{
}
CSelectCL::CSelectCL()
{
}
}

CLoadingSV::CLoadingSV()
{
}
CLoadingCL::CLoadingCL()
{
}

int CLoadingSV::update()
{
    switch (CLoading::update()) {
    case th105::SceneBattle:
        return th105::SceneBattleSV;
    case th105::SceneLoading:
        return th105::SceneLoadingSV;
    default:
        return th105::SceneBattleSV;
    }
}

int CLoadingCL::update()
{
    switch (CLoading::update()) {
    case th105::SceneBattle:
        return th105::SceneBattleCL;
    case th105::SceneLoading:
        return th105::SceneLoadingCL;
    default:
        return th105::SceneBattleCL;
    }
}
