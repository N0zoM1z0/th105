#include "BattleObjectManagerRuntime.hpp"

namespace th105 {

void BattleObjectManager::reset_render_state()
{
    vertices_48[0].screen_x_00 = -0.5f;
    vertices_48[0].screen_y_04 = -0.5f;
    const bool transfer_pending = !renderers_28.empty();
    vertices_48[1].screen_x_00 = 639.5f;
    runtime_tick_114 = 0;
    vertices_48[3].color_10 = 0xffffffffu;
    vertices_48[1].screen_y_04 = -0.5f;
    vertices_48[2].color_10 = 0xffffffffu;
    vertices_48[2].screen_x_00 = -0.5f;
    vertices_48[1].color_10 = 0xffffffffu;
    vertices_48[0].color_10 = 0xffffffffu;
    vertices_48[2].screen_y_04 = 479.5f;
    effect_level_f8 = 0xff;
    vertices_48[3].screen_y_04 = 479.5f;
    effect_level_delta_fc = 0;
    vertices_48[3].screen_x_00 = 639.5f;
    vertices_48[3].z_08 = 1.0f;
    vertices_48[2].z_08 = 1.0f;
    vertices_48[1].z_08 = 1.0f;
    vertices_48[0].z_08 = 1.0f;
    vertices_48[3].reciprocal_w_0c = 1.0f;
    vertices_48[2].reciprocal_w_0c = 1.0f;
    vertices_48[1].reciprocal_w_0c = 1.0f;
    vertices_48[0].reciprocal_w_0c = 1.0f;
    drift_e8 = 0.0f;
    drift_e0 = 0.0f;
    drift_ec = 0.3f;
    drift_e4 = 0.3f;
    background_z_108 = 0.0f;
    background_y_104 = 0.0f;
    background_x_100 = 0.0f;
    background_offset_y_110 = 0.0f;
    background_offset_x_10c = 0.0f;

    if (transfer_pending) {
        std::list<BackgroundBase *> &active = owned_34;
        do {
            active.push_back(renderers_28.front());
            renderers_28.pop_front();
        } while (!renderers_28.empty());
    }

    SetEvent(event_b_24);
}

} // namespace th105
