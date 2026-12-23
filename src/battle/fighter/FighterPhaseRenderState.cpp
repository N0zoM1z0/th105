#include "battle/fighter/FighterPhaseRenderState.hpp"
#include "battle/BattleRenderHelpers.hpp"
#include "engine/CRenderer.hpp"

#include <list>
#include <stddef.h>

namespace th105 {

typedef char
    PhaseRenderState_period_off[(offsetof(FighterPhaseRenderState, period) == 0x0c) ? 1 : -1];
typedef char PhaseRenderState_divisor_off[(offsetof(FighterPhaseRenderState, alpha_divisor) == 0x0e)
                                              ? 1
                                              : -1];
typedef char
    PhaseRenderState_mask_off[(offsetof(FighterPhaseRenderState, color_mask) == 0x10) ? 1 : -1];

FighterPhaseRenderState::FighterPhaseRenderState()
{
    alpha_divisor = 15;
    period = 5;
    entries.clear();
}

signed char FighterPhaseRenderState::set_period(signed char value)
{
    period = value;
    return value;
}

int FighterPhaseRenderState::set_color_mask(int value)
{
    color_mask = value;
    return value;
}

void FighterPhaseRenderState::pop_front_if_any()
{
    if (entries.size() > 0)
        entries.erase(entries.begin());
}

void FighterPhaseRenderState::render_afterimages()
{
    if (entries.size() == 0 || period <= 0)
        return;

    std::list<PhaseRenderEntry>::iterator end = entries.end();
    std::list<PhaseRenderEntry>::iterator it = entries.begin();
    CSpriteEx sprite;
    int index = 0;
    for (; it != end; ++it, ++index) {
        if (index % period != (period - 1))
            continue;

        switch (it->blend_mode) {
        case PhaseBlendAlpha:
            g_renderer.set_blend_mode(RenderBlendAlpha);
            break;
        case PhaseBlendAdditive:
            g_renderer.set_blend_mode(RenderBlendAdditive);
            break;
        case PhaseBlendSubtract:
            g_renderer.set_blend_mode(RenderBlendReverseSubtract);
            break;
        }

        const unsigned source_color = it->sprite.vertices[0].color;
        sprite = it->sprite;

        const unsigned alpha = ((source_color >> 24) * index) / alpha_divisor;
        const unsigned color = (source_color & color_mask) | (alpha << 24);
        sprite.vertices[3].color = color;
        sprite.vertices[2].color = color;
        sprite.vertices[1].color = color;
        sprite.vertices[0].color = color;

        g_battle_camera.apply_to_sprite(&sprite);
        sprite.finalize_render();
    }
}

void FighterPhaseRenderState::enqueue(const CSpriteEx *source, signed char blend)
{
    PhaseRenderEntry entry;
    entries.push_back(entry);
    entries.back().sprite = *source;
    entries.back().blend_mode = blend;
    if (static_cast<int>(entries.size()) > alpha_divisor)
        entries.pop_front();
}

} // namespace th105
