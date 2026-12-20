#include "AnimationRenderVirtuals.hpp"
#include "engine/RenderModeManager.hpp"

namespace th105 {

void AuxiliarySprite::finish_render_pass()
{
    g_render_mode_manager.apply_stencil_pass(StencilToggle, 0);
    g_battle_render_pass += 2;
}

} // namespace th105
