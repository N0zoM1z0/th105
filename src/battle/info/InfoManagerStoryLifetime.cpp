#include "InfoManager.hpp"

namespace th105 {

CInfoManagerStory::CInfoManagerStory()
{
    CInfoManagerStory::load_resources();
}

CInfoManagerStory::~CInfoManagerStory()
{
    CInfoManagerBase::release_resources();
}

} // namespace th105
