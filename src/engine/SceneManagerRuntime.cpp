#include "RenderModeManager.hpp"
#include "SceneManager.hpp"
#include "ui/scene/SceneTransitionState.hpp"
#include "audio/BgmService.hpp"
#include "audio/WaveService.hpp"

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
    g_render_mode_manager.set_sampler_filter(D3DFilterPoint);
    g_render_mode_manager.set_cull_mode(D3DCullNone);
    g_render_mode_manager.set_depth_state(0, 0);
    g_render_mode_manager.set_alpha_state(1, 1);
    g_render_mode_manager.set_blend_mode(RenderBlendAlpha);
    g_render_mode_manager.set_sampler_state(0, 1, 1);
    g_render_mode_manager.set_sampler_state(0, 2, 1);
    g_render_mode_manager.set_sampler_state(1, 1, 1);
    g_render_mode_manager.set_sampler_state(1, 2, 1);

    g_bgm_service.initialize();
    g_wave_service_lifetime.initialize();
    initialize_scene_resources();
    start_async_engine_scene_load(1);
}
