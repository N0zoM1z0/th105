#include "BattleObjectManagerRuntime.hpp"

namespace th105 {

void BattleObjectManager::reset_render_state()
{
    vertices[0].screen_x = -0.5f;
    vertices[0].screen_y = -0.5f;
    const bool transfer_pending = !renderers.empty();
    vertices[1].screen_x = 639.5f;
    runtime_tick = 0;
    vertices[3].color_10 = 0xffffffffu;
    vertices[1].screen_y = -0.5f;
    vertices[2].color_10 = 0xffffffffu;
    vertices[2].screen_x = -0.5f;
    vertices[1].color_10 = 0xffffffffu;
    vertices[0].color_10 = 0xffffffffu;
    vertices[2].screen_y = 479.5f;
    effect_level = 0xff;
    vertices[3].screen_y = 479.5f;
    effect_level_delta = 0;
    vertices[3].screen_x = 639.5f;
    vertices[3].z_08 = 1.0f;
    vertices[2].z_08 = 1.0f;
    vertices[1].z_08 = 1.0f;
    vertices[0].z_08 = 1.0f;
    vertices[3].reciprocal_w = 1.0f;
    vertices[2].reciprocal_w = 1.0f;
    vertices[1].reciprocal_w = 1.0f;
    vertices[0].reciprocal_w = 1.0f;
    drift_e8 = 0.0f;
    drift_e0 = 0.0f;
    drift_ec = 0.3f;
    drift_e4 = 0.3f;
    background_blue_adjustment = 0.0f;
    background_green_adjustment = 0.0f;
    background_red_adjustment = 0.0f;
    background_offset_y = 0.0f;
    background_offset_x = 0.0f;

    if (transfer_pending) {
        std::list<BackgroundBase *> &active = owned;
        do {
            active.push_back(renderers.front());
            renderers.pop_front();
        } while (!renderers.empty());
    }

    SetEvent(event_b);
}

} // namespace th105
