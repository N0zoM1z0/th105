#include "CBaseEffectLifetime.hpp"
#include "battle/animation/D3DXEffectInterface.hpp"
#include "engine/D3DBackendListenerRuntime.hpp"

namespace th105 {


CBaseEffect::CBaseEffect()
    : effect_(0)
{
}

CBaseEffect::~CBaseEffect()
{
    if (effect_ != 0) {
        effect_->release();
        effect_ = 0;
    }
}

void CBaseEffect::on_device_lost()
{
    if (effect_ != 0)
        effect_->OnLostDevice();
}

void CBaseEffect::on_device_reset()
{
    if (effect_ != 0)
        effect_->OnResetDevice();
}

void CBaseEffect::shutdown()
{
    remove_reset_listener(this);
    if (effect_ != 0) {
        effect_->release();
        effect_ = 0;
    }
}

} // namespace th105
