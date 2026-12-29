#include "battle/fighter/AfterimageTrail.hpp"
#include "battle/BattleRenderHelpers.hpp"
#include "engine/CRenderer.hpp"

#include <list>
#include <stddef.h>

namespace th105 {

typedef char AfterimageTrail_period_off[(offsetof(AfterimageTrail, period) == 0x0c) ? 1 : -1];
typedef char
    AfterimageTrail_divisor_off[(offsetof(AfterimageTrail, alpha_divisor) == 0x0e) ? 1 : -1];
typedef char AfterimageTrail_mask_off[(offsetof(AfterimageTrail, color_mask) == 0x10) ? 1 : -1];

AfterimageTrail::AfterimageTrail()
{
    alpha_divisor = 15;
    period = 5;
    entries.clear();
}

signed char AfterimageTrail::set_period(signed char value)
{
    period = value;
    return value;
}

int AfterimageTrail::set_color_mask(int value)
{
    color_mask = value;
    return value;
}

void AfterimageTrail::pop_front_if_any()
{
    if (entries.size() > 0)
        entries.erase(entries.begin());
}

void AfterimageTrail::render_afterimages()
{
    if (entries.size() == 0 || period <= 0)
        return;

    std::list<AfterimageSample>::iterator end = entries.end();
    std::list<AfterimageSample>::iterator it = entries.begin();
    CSpriteEx sprite;
    int index = 0;
    for (; it != end; ++it, ++index) {
        if (index % period != (period - 1))
            continue;

        switch (it->blend_mode) {
        case AfterimageBlendAlpha:
            g_renderer.set_blend_mode(RenderBlendAlpha);
            break;
        case AfterimageBlendAdditive:
            g_renderer.set_blend_mode(RenderBlendAdditive);
            break;
        case AfterimageBlendSubtract:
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

void AfterimageTrail::enqueue(const CSpriteEx *source, signed char blend)
{
    AfterimageSample entry;
    entries.push_back(entry);
    entries.back().sprite = *source;
    entries.back().blend_mode = blend;
    if (static_cast<int>(entries.size()) > alpha_divisor)
        entries.pop_front();
}

} // namespace th105
