#include "BattleManagerBase.hpp"

namespace th105 {

CBattleManagerBase::CBattleManagerBase()
{
}
CBattleManagerBase::~CBattleManagerBase()
{
}

// The base and all three derived managers share the empty slot at 0x0041F890.
void CBattleManagerBase::on_runtime_reset()
{
}

} // namespace th105
