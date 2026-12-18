#include "BattleBaseEffectLifetime.hpp"
#include "battle/animation/D3DXEffectInterface.hpp"
#include "engine/D3DBackendListenerRuntime.hpp"

namespace th105 {


BattleBaseEffect::BattleBaseEffect()
    : effect_04(0)
{
}

BattleBaseEffect::~BattleBaseEffect()
{
    if (effect_04 != 0) {
        effect_04->release();
        effect_04 = 0;
    }
}

void BattleBaseEffect::on_device_lost()
{
    if (effect_04 != 0)
        effect_04->OnLostDevice();
}

void BattleBaseEffect::on_device_reset()
{
    if (effect_04 != 0)
        effect_04->OnResetDevice();
}

void BattleBaseEffect::shutdown()
{
    remove_reset_listener(this);
    if (effect_04 != 0) {
        effect_04->release();
        effect_04 = 0;
    }
}

} // namespace th105
