#include "Fade.hpp"
#include "battle/BattleManagerBase.hpp"
#include "battle/BattlePhaseBlock.hpp"
#include "Opening.hpp"
#include "Ending.hpp"
#include "engine/RenderModeManager.hpp"
#include "battle/BattleController.hpp"
#include "battle/BattleScenes.hpp"
#include "battle/animation/EffectSprite.hpp"
#include "ui/design/UiPrimitives.hpp"

#include <stddef.h>

namespace th105 {

extern float __cdecl lookup_orientation_cosine_quantized_abs(float phase);

bool CBattle::render()
{
    if (g_render_mode_manager.begin_frame()) {
        g_scene_renderer->render_battle();
        g_render_mode_manager.finish_frame();
        return true;
    }
    return false;
}

} // namespace th105

using th105::g_render_mode_manager;

namespace {
enum {
    FADE_MIDPOINT_TICK = 60,
    FADE_END_TICK = 120
};
}

bool CFade::initialize()
{
    fade_tick = 0;
    tint_rgb = 0;
    return true;
}

bool CFade::update_fade()
{
    if (fade_tick == FADE_END_TICK) {
        fade_tick = 0;
        tint_rgb = 0;
    }
    if (fade_tick != 0)
        ++fade_tick;
    return true;
}

bool CFade::advance_to_midpoint()
{
    if (fade_tick == FADE_MIDPOINT_TICK)
        return true;
    // A new request during the reveal resumes covering at the same opacity.
    if (fade_tick > FADE_MIDPOINT_TICK)
        fade_tick = FADE_END_TICK - fade_tick;
    ++fade_tick;
    return false;
}

bool CFade::render()
{
    if (fade_tick == 0)
        return true;

    if (g_render_mode_manager.begin_frame()) {
        int alpha_numerator;
        if (fade_tick > FADE_MIDPOINT_TICK)
            alpha_numerator = 255 * (FADE_END_TICK - fade_tick);
        else
            alpha_numerator = 255 * fade_tick;

        g_render_mode_manager.draw_rect(
            0.0f,
            0.0f,
            640.0f,
            480.0f,
            tint_rgb | ((alpha_numerator / FADE_MIDPOINT_TICK) << 24),
            1);
        g_render_mode_manager.finish_frame();
        return true;
    }
    return false;
}

namespace th105 {

bool Ending::render()
{
    bool result = g_render_mode_manager.begin_frame();
    if (!result)
        return result;

    g_render_mode_manager.prepare_frame();
    if (cluster.ending_alpha < 0xff) {
        g_battle_phase_block->render_scenario();
        cluster.render();
    }

    if (cluster.ending_alpha != 0) {
        g_render_mode_manager.draw_rect(
            0.0f,
            0.0f,
            640.0f,
            480.0f,
            static_cast<unsigned>(cluster.ending_alpha) << 24,
            1);
    }

    g_render_mode_manager.finish_frame();
    return 1;
}

} // namespace th105

bool Opening::render()
{
    if (g_render_mode_manager.begin_frame()) {
        g_render_mode_manager.prepare_frame();
        cluster.render();
        g_render_mode_manager.finish_frame();
        return true;
    }
    return false;
}
