#include "ui/select/SelectConstructor.hpp"
#include "ui/design/DesignObjects.hpp"
#include "ui/menu/MenuCursor.hpp"
#include "engine/RenderModeManager.hpp"
#include <math.h>
namespace th105 {
extern "C" const int select_character_ids_61c8[];
void __cdecl draw_profile_overlay(unsigned char alpha);

bool CSelect::render()
{
    if (!g_render_mode_manager.begin_frame())
        return false;
    g_render_mode_manager.set_sampler_filter(D3DFilterLinear);
    background_2b8.render(0.0f, 0.0f);
    for (int i = 0; i < 16; ++i) {
        if (slots_5bc[i]->enabled) {
            g_render_mode_manager.draw_rect(slots_5bc[i]->position_x,
                static_cast<float>(slots_5bc[i]->position_y + 95.0),
                static_cast<float>(slots_5bc[i]->position_x + 47.0),
                static_cast<float>(slots_5bc[i]->position_y + 95.0 + 5.0), 0x60000000, 1);
        }
    }
    character_design.render_through(115);
    if (extra_textures[0] && fields_090[0]) {
        extra_images[0].render(0.0f, 0.0f);
        selected_effects[0]->render_effects_for_layer(0);
    }
    if (extra_textures[1] && fields_090[1]) {
        extra_images[1].render(640.0f, 0.0f);
        selected_effects[1]->render_effects_for_layer(1);
    }
    for (int player = 0; player < 2; ++player) {
        if (fields_090[player]) {
            MenuCursorState *cursor = character_cursors[player];
            int selected = cursor[0].selection + 4 * cursor[1].selection;
            cursor_images[player].render(slots_5bc[selected]->position_x, slots_5bc[selected]->position_y);
            int character = select_character_ids_61c8[selected];
            if (character != 15)
                names_350.render(slots_5fc[player]->position_x, slots_5fc[player]->position_y, 0, character);
            else
                random_names_3f8.render(slots_5fc[player]->position_x, slots_5fc[player]->position_y);
        }
    }
    character_design.render_through(301);
    for (int player = 0; player < 2; ++player) {
        if (fields_090[player] && slots_604[player]->enabled)
            player_names[player]->render(
                static_cast<float>(slots_604[player]->position_x + 88.0),
                static_cast<float>(slots_604[player]->position_y + 10.0));
    }
    character_design.render();
    if (stage_panel_alpha) {
        draw_profile_overlay(stage_panel_alpha);
        g_render_mode_manager.draw_rect(0.0f,
            static_cast<float>(stage_preview_anchor->position_y - 6.0),
            640.0f, static_cast<float>(stage_preview_anchor->position_y + 80.0 - 6.0),
            (static_cast<unsigned>(stage_panel_alpha) << 23) | 0xFFFFFF, 1);
        stage_design.set_color(
            (static_cast<unsigned>(stage_panel_alpha) << 24) | 0xFFFFFF);
        for (int row = 0; row < 7; ++row) {
            int count = stage_choice_count;
            int selected = (stage_cursor.selection + count + row - 3) % count;
            float distance = static_cast<float>(row - 3 + static_cast<double>(stage_row_offset));
            distance = static_cast<float>(distance * 80.0);
            float picture_x = stage_preview_anchor->position_x;
            float picture_y = stage_preview_anchor->position_y + distance;
            float name_x = stage_name_anchor->position_x;
            float name_y = stage_name_anchor->position_y + distance;
            float music_x = bgm_label_anchor->position_x;
            float music_y = bgm_label_anchor->position_y + distance;
            double alpha = (255.0 - static_cast<float>(fabs(distance))) *
                stage_panel_alpha / 255.0;
            if (alpha < 0.0)
                alpha = 0.0;
            unsigned color = (static_cast<unsigned>(static_cast<unsigned char>(alpha)) << 24) | 0xFFFFFF;
            stage_preview_images[selected].set_color(color);
            stage_name_images[selected].set_color(color);
            bgm_labels.set_color(color);
            stage_preview_images[selected].render(picture_x, picture_y);
            stage_name_images[selected].render(name_x, name_y);
            int alternate = row == 3 && bgm_cursor.selection != 0 ? 1 : 0;
            bgm_labels.render(music_x, music_y, 0, selected + 15 * alternate);
        }
        double alpha = (1.0 - static_cast<float>(fabs(stage_row_offset))) * stage_panel_alpha;
        if (alpha < 0.0)
            alpha = 0.0;
        for (int i = 0; i < 3; ++i)
            stage_controls[i]->set_color((static_cast<unsigned>(static_cast<unsigned char>(alpha)) << 24) | 0xFFFFFF);
        stage_design.render();
    }
    g_render_mode_manager.set_sampler_filter(D3DFilterPoint);
    guides[0].render();
    guides[1].render();
    g_render_mode_manager.finish_frame();
    return true;
}
} // namespace th105
