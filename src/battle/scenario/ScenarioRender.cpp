#include "engine/Sprite.hpp"
#include "battle/scenario/ScenarioData.hpp"
// CScenarioData primary vtable slot 0x0c, JP1.06a 0x00457F90.
// Uses the shared scenario, text, list-entry and result owners.
// See SCENARIO_RENDER_2026_10_29.md.
#include "engine/CRenderer.hpp"
#include "battle/effects/SystemEffectManager.hpp"
#include "assets/TextFontOwner.hpp"
#include "battle/scenario/ScriptCommandRegistry.hpp"
#include <list>
#include <map>
#include <string>
#include <stddef.h>

namespace th105 {

void CScenarioData::render()
{
    g_renderer.set_blend_mode(RenderBlendAlpha);

    std::list<ScenarioRenderEntry>::iterator render_it;
    render_it = background_layers.begin();
    for (; render_it != background_layers.end(); ++render_it)
        render_it->sprite.render(0.0f, 0.0f);

    render_it = cg_layers.begin();
    for (; render_it != cg_layers.end(); ++render_it)
        render_it->sprite.render(0.0f, 0.0f);

    std::map<std::string, ScenarioTextEntryDC>::iterator it;
    for (it = actors.begin(); it != actors.end(); ++it) {
        if (it->second.resource_handle != 0) {
            if (it->second.focused == 0)
                it->second.render_dynamic();
        }
    }

    for (it = actors.begin(); it != actors.end(); ++it) {
        if (it->second.resource_handle != 0) {
            if (it->second.focused != 0)
                it->second.render_dynamic();
        }
    }

    system_effects.render_each(&SystemEffectObjectBase::render_effect);
    g_renderer.set_blend_mode(RenderBlendAlpha);

    if (dialogue_window_half_height != 0) {
        if (dialogue_window_argb != 0) {
            const float bottom = static_cast<float>(
                static_cast<double>(dialogue_window_half_height) * 2.0 + 392.0);
            g_renderer.draw_rect(
                8.0f, 392.0f, 632.0f, bottom,
                static_cast<unsigned>(dialogue_window_argb), 1);

            if (dialogue_window_requested != 0) {
                render_it = dialogue_text_layers.begin();
                for (; render_it != dialogue_text_layers.end(); ++render_it) {
                    CSprite *sprite = &render_it->sprite;
                    float scale = static_cast<float>(
                        static_cast<double>(dialogue_window_half_height) /
                            DialogueWindowOpenHalfHeight);
                    sprite->scale_x = 1.0f;
                    sprite->scale_y = scale;
                    render_it->sprite.render(0.0f, 394.0f);
                }
            }
        } else if (dialogue_window_requested != 0) {
            render_it = dialogue_text_layers.begin();
            for (; render_it != dialogue_text_layers.end(); ++render_it) {
                CSprite *sprite = &render_it->sprite;
                sprite->scale_x = 1.0f;
                sprite->scale_y = 1.0f;
                render_it->sprite.render(0.0f, 392.0f);
            }
        }
    }

    story_result.render();
}

} // namespace th105
