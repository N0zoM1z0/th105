#pragma once

#include "AnimationRenderVirtuals.hpp"
#include "battle/BattleBaseEffectLifetime.hpp"
#include "D3DXEffectInterface.hpp"

namespace th105 {

// The observed effect service uses the D3DX-compatible COM call surface.
typedef D3DXEffectInterface RenderEffectService;

} // namespace th105
