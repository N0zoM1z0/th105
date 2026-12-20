#include "engine/Sprite.hpp"
#include "battle/scenario/ScenarioData.hpp"
// CScenarioData primary vtable slot 0x0c, JP1.06a 0x00457F90.
// Uses the shared scenario, text, list-entry and result owners.
// See SCENARIO_RENDER_2026_10_29.md.
#include "engine/RenderModeManager.hpp"
#include "battle/effects/SystemEffectManager.hpp"
#include "assets/TextFontOwner.hpp"
#include "battle/scenario/ScriptCommandRegistry.hpp"
#include "ui/design/UiPrimitives.hpp"
#include <list>
#include <map>
#include <string>
#include <stddef.h>

namespace th105 {

void CScenarioData::render()
{
    g_render_mode_manager.set_blend_mode(1);

    std::list<ScenarioRenderEntry9C>::iterator render_it;
    render_it = render_entries_338.begin();
    for (; render_it != render_entries_338.end(); ++render_it)
        render_it->sprite_004.render(0.0f, 0.0f);

    render_it = render_entries_344.begin();
    for (; render_it != render_entries_344.end(); ++render_it)
        render_it->sprite_004.render(0.0f, 0.0f);

    std::map<std::string, ScenarioTextEntryDC>::iterator it;
    for (it = text_entries.begin(); it != text_entries.end(); ++it) {
        if (it->second.resource_handle != 0) {
            if (it->second.flag_0d7 == 0)
                it->second.render_dynamic();
        }
    }

    for (it = text_entries.begin(); it != text_entries.end(); ++it) {
        if (it->second.resource_handle != 0) {
            if (it->second.flag_0d7 != 0)
                it->second.render_dynamic();
        }
    }

    system_effects.render_each(&SystemEffectObjectBase::render_effect);
    g_render_mode_manager.set_blend_mode(1);

    if (dialogue_window_half_height != 0) {
        if (dialogue_window_argb != 0) {
            const float bottom = static_cast<float>(
                static_cast<double>(dialogue_window_half_height) * 2.0 + 392.0);
            g_render_mode_manager.draw_rect(
                8.0f, 392.0f, 632.0f, bottom,
                static_cast<unsigned>(dialogue_window_argb), 1);

            if (dialogue_window_requested != 0) {
                render_it = dialogue_text_layers.begin();
                for (; render_it != dialogue_text_layers.end(); ++render_it) {
                    CSprite *sprite = &render_it->sprite_004;
                    float scale = static_cast<float>(
                        static_cast<double>(dialogue_window_half_height) /
                            DialogueWindowOpenHalfHeight);
                    sprite->scale_x = 1.0f;
                    sprite->scale_y = scale;
                    render_it->sprite_004.render(0.0f, 394.0f);
                }
            }
        } else if (dialogue_window_requested != 0) {
            render_it = dialogue_text_layers.begin();
            for (; render_it != dialogue_text_layers.end(); ++render_it) {
                CSprite *sprite = &render_it->sprite_004;
                sprite->scale_x = 1.0f;
                sprite->scale_y = 1.0f;
                render_it->sprite_004.render(0.0f, 392.0f);
            }
        }
    }

    result_resources.render();
}

} // namespace th105
