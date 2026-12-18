#include "ui/select/SelectNetworkScenes.hpp"
#include "ui/scene/LoadingScene.hpp"

namespace th105 {
CSelectSV::CSelectSV() {}
CSelectCL::CSelectCL() {}
}

CLoadingSV::CLoadingSV() {}
CLoadingCL::CLoadingCL() {}

int CLoadingSV::update()
{
    switch (CLoading::update()) {
    case 5: return 13;
    case 6: return 10;
    default: return 13;
    }
}

int CLoadingCL::update()
{
    switch (CLoading::update()) {
    case 5: return 14;
    case 6: return 11;
    default: return 14;
    }
}
