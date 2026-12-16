#include "RenderModeManager.hpp"
#include "SceneManager.hpp"
#include "ui/SceneTransitionState.hpp"
#include "audio/BgmService.hpp"

namespace th105 {

struct WaveBootstrapServiceView {
    void initialize_401990();
    void release_buffers();
};

extern WaveBootstrapServiceView g_wave_bootstrap_service;

void __cdecl initialize_scene_resources_43e2e0();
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
    g_wave_bootstrap_service.release_buffers();
    g_bgm_service.shutdown();
}

void CSceneManager::initialize()
{
    using namespace th105;
    g_render_mode_manager.set_mode(1);
    g_render_mode_manager.set_state_22(1);
    g_render_mode_manager.set_gate_states(0, 0);
    g_render_mode_manager.set_pair_state(1, 1);
    g_render_mode_manager.set_blend_mode(1);
    g_render_mode_manager.set_sampler_state(0, 1, 1);
    g_render_mode_manager.set_sampler_state(0, 2, 1);
    g_render_mode_manager.set_sampler_state(1, 1, 1);
    g_render_mode_manager.set_sampler_state(1, 2, 1);

    g_bgm_service.initialize();
    g_wave_bootstrap_service.initialize_401990();
    initialize_scene_resources_43e2e0();
    start_async_engine_scene_load(1);
}
