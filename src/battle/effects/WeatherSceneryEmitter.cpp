#include "WeatherSceneryEmitter.hpp"
#include "WeatherScenery.hpp"
#include "battle/BattleCamera.hpp"
#include "battle/animation/EffectSprite.hpp"
#include "engine/CRenderer.hpp"
#include "engine/D3DRenderStates.hpp"

namespace th105 {

void WeatherScenery::set_sky_weather(int weather_id)
{
    if (sky_weather != weather_id) {
        sky_weather = weather_id;
        refresh_stage_sky(g_battle_stage);
    }
}

WeatherEffectObject *WeatherScenery::emit_effect(int effect_id, float x, float y, int facing,
                                                 int layer)
{
    return emitter.spawn_effect(effect_id, x, y, facing, layer, 0);
}

void WeatherScenery::render_emitter_layer(signed char layer)
{
    emitter.render_effects_for_layer(layer);
}

void WeatherScenery::render_background_effects()
{
    g_renderer.set_blend_mode(RenderBlendAlpha);
    g_renderer.set_sampler_filter(D3DFilterLinear);
    g_renderer.set_sampler_state(0, D3DSamplerAddressV, D3DAddressClamp);

    for (std::deque<SkyLayer>::iterator it = sky_layers.begin(); it != sky_layers.end(); ++it) {
        CSpriteEx *sprite = it->sprite;
        if (sprite != 0) {
            sprite->reset_transform();
            sprite->scale_x(3.0f);
            sprite->scale_y(3.0f);
            sprite->scale_z(3.0f);
            sprite->translate(0.0f, -100.0f, 0.0f);
            g_battle_camera.place_background_sprite(sprite, 1.0f, 1.0f);
            sprite->set_color((it->alpha << 24) | 0x00ffffffu);
            sprite->finalize_render();
        } else if (it != sky_layers.begin()) {
            g_renderer.draw_rect(0.0f, 0.0f, 640.0f, 480.0f, it->alpha << 24, true);
        }
    }

    g_renderer.set_sampler_state(0, D3DSamplerAddressV, D3DAddressWrap);
    g_renderer.set_sampler_filter(D3DFilterPoint);
}

} // namespace th105
