#pragma once

#include "AnimationRenderVirtuals.hpp"
#include "battle/CBaseEffectLifetime.hpp"
#include "D3DXEffectInterface.hpp"

namespace th105 {

// The effect service is used through a D3DX-compatible COM interface.
typedef D3DXEffectInterface RenderEffectService;

} // namespace th105
