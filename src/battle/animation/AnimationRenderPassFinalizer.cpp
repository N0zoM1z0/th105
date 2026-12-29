#include "AnimationRenderVirtuals.hpp"
#include "engine/CRenderer.hpp"

namespace th105 {

void AuxiliarySprite::finish_render_pass()
{
    g_renderer.apply_stencil_pass(StencilToggle, 0);
    g_stencil_reference += 2;
}

} // namespace th105
