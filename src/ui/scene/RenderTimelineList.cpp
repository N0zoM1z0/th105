#include "SceneRenderClusterRuntime.hpp"
#include "engine/RenderModeManager.hpp"

namespace th105 {

void SceneRenderCluster::render()
{
    g_render_mode_manager.set_sampler_filter(D3DFilterLinear);
    g_render_mode_manager.set_blend_mode(RenderBlendAlpha);

    for (std::list<RenderTimelineEntry>::iterator it = pictures_in_draw_order.begin();
         it != pictures_in_draw_order.end(); ++it) {
        it->render();
    }

    g_render_mode_manager.set_sampler_filter(D3DFilterPoint);
    g_render_mode_manager.set_sampler_state(0, D3DSamplerAddressU, D3DAddressWrap);
    g_render_mode_manager.set_sampler_state(0, D3DSamplerAddressV, D3DAddressWrap);
    g_render_mode_manager.set_blend_mode(RenderBlendAlpha);
}

} // namespace th105
