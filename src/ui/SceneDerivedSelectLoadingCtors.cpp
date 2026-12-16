#include "ui/SelectNetworkScenes.hpp"

namespace th105 {
class CLoading {
public:
    CLoading();
    virtual ~CLoading();
private:
    unsigned char bytes_004[0xB8];
};
class CLoadingSV : public CLoading { public: CLoadingSV(); };
class CLoadingCL : public CLoading { public: CLoadingCL(); };
CSelectSV::CSelectSV() {}
CSelectCL::CSelectCL() {}
CLoadingSV::CLoadingSV() {}
CLoadingCL::CLoadingCL() {}
}
