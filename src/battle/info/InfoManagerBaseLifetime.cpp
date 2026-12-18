#include "InfoManager.hpp"
#include "battle/collision/Collision.hpp"

namespace th105 {

CInfoManagerBase::CInfoManagerBase()
{
    g_info_manager = reinterpret_cast<InfoManager *>(this);
}

CInfoManagerBase::~CInfoManagerBase()
{
}

} // namespace th105
