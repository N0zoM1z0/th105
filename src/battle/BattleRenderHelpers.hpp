#pragma once

#include "battle/BattleCamera.hpp"

#include "battle/background/BackgroundBase.hpp"

namespace th105 {

struct BattleObjectManagerRenderView {
    void dispatch_render_sprite(CSpriteEx *sprite);
};

extern BattleObjectManagerRenderView *g_battle_object_manager_render;

} // namespace th105
