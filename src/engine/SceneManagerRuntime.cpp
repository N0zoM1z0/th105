#include "CRenderer.hpp"
#include "SceneManager.hpp"
#include "ui/scene/SceneTransitionState.hpp"
#include "audio/BgmService.hpp"
#include "audio/WaveService.hpp"
#include "engine/D3DRenderStates.hpp"

namespace th105 {

void __cdecl initialize_scene_resources();
void __cdecl shutdown_scene_resources();
void __cdecl update_scene_runtime();
unsigned char __cdecl render_scene_fade_overlay();

} // namespace th105

void CSceneManager::update()
{
    th105::update_scene_runtime();
}

unsigned char CSceneManager::render()
{
    return th105::render_scene_fade_overlay();
}

void CSceneManager::shutdown()
{
    using namespace th105;
    shutdown_scene_resources();
    g_wave_service_lifetime.release_buffers();
    g_bgm_service.shutdown();
}

void CSceneManager::initialize()
{
    using namespace th105;
    g_renderer.set_sampler_filter(D3DFilterPoint);
    g_renderer.set_cull_mode(D3DCullNone);
    g_renderer.set_depth_state(0, 0);
    g_renderer.set_alpha_state(1, 1);
    g_renderer.set_blend_mode(RenderBlendAlpha);
    g_renderer.set_sampler_state(0, D3DSamplerAddressU, D3DAddressWrap);
    g_renderer.set_sampler_state(0, D3DSamplerAddressV, D3DAddressWrap);
    g_renderer.set_sampler_state(1, D3DSamplerAddressU, D3DAddressWrap);
    g_renderer.set_sampler_state(1, D3DSamplerAddressV, D3DAddressWrap);

    g_bgm_service.initialize();
    g_wave_service_lifetime.initialize();
    initialize_scene_resources();
    start_async_engine_scene_load(SceneLoadEventSounds);
}
