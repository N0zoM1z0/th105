#pragma once
#include "battle/animation/EffectSprite.hpp"

namespace th105 {



typedef char CheckCSpriteSize[
    sizeof(CSprite) == 0x94 ? 1 : -1];

} // namespace th105
