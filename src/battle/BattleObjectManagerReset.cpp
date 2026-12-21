#include "BattleObjectManagerRuntime.hpp"

namespace th105 {

void BattleObjectManager::reset_render_state()
{
    overlay_quad[0].screen_x = -0.5f;
    overlay_quad[0].screen_y = -0.5f;
    const bool had_active_backgrounds = !active_backgrounds.empty();
    overlay_quad[1].screen_x = 639.5f;
    background_update_tick = 0;
    overlay_quad[3].diffuse_argb = 0xffffffffu;
    overlay_quad[1].screen_y = -0.5f;
    overlay_quad[2].diffuse_argb = 0xffffffffu;
    overlay_quad[2].screen_x = -0.5f;
    overlay_quad[1].diffuse_argb = 0xffffffffu;
    overlay_quad[0].diffuse_argb = 0xffffffffu;
    overlay_quad[2].screen_y = 479.5f;
    overlay_transparency = 0xff;
    overlay_quad[3].screen_y = 479.5f;
    overlay_transparency_delta = 0;
    overlay_quad[3].screen_x = 639.5f;
    overlay_quad[3].screen_z = 1.0f;
    overlay_quad[2].screen_z = 1.0f;
    overlay_quad[1].screen_z = 1.0f;
    overlay_quad[0].screen_z = 1.0f;
    overlay_quad[3].reciprocal_w = 1.0f;
    overlay_quad[2].reciprocal_w = 1.0f;
    overlay_quad[1].reciprocal_w = 1.0f;
    overlay_quad[0].reciprocal_w = 1.0f;
    overlay_v0_scroll = 0.0f;
    overlay_u0_scroll = 0.0f;
    overlay_v1_scroll = 0.3f;
    overlay_u1_scroll = 0.3f;
    background_blue_adjustment = 0.0f;
    background_green_adjustment = 0.0f;
    background_red_adjustment = 0.0f;
    background_offset_y = 0.0f;
    background_offset_x = 0.0f;

    if (had_active_backgrounds) {
        std::list<BackgroundBase *> &retirement_queue = retired_backgrounds;
        do {
            retirement_queue.push_back(active_backgrounds.front());
            active_backgrounds.pop_front();
        } while (!active_backgrounds.empty());
    }

    SetEvent(background_release_event);
}

} // namespace th105
