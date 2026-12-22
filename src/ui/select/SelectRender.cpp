#include "ui/select/SelectConstructor.hpp"
#include "ui/design/DesignObjects.hpp"
#include "ui/menu/MenuCursor.hpp"
#include "engine/CRenderer.hpp"
#include <math.h>
namespace th105 {
extern "C" const int select_character_grid_ids[];
void __cdecl draw_profile_overlay(unsigned char alpha);

static const unsigned int CharacterDesignBeforePortraits = 115;
static const unsigned int CharacterDesignBeforeProfileNames = 301;

bool CSelect::render()
{
    if (!g_renderer.begin_frame())
        return false;
    g_renderer.set_sampler_filter(D3DFilterLinear);
    character_backdrop.render(0.0f, 0.0f);
    for (int i = 0; i < 16; ++i) {
        if (character_cell_anchors[i]->enabled) {
            g_renderer.draw_rect(character_cell_anchors[i]->position_x,
                static_cast<float>(character_cell_anchors[i]->position_y + 95.0),
                static_cast<float>(character_cell_anchors[i]->position_x + 47.0),
                static_cast<float>(character_cell_anchors[i]->position_y + 95.0 + 5.0), 0x60000000, 1);
        }
    }
    character_design.render_through(CharacterDesignBeforePortraits);
    if (portrait_textures[0] && show_character_panel[0]) {
        portrait_images[0].render(0.0f, 0.0f);
        selected_effects[0]->render_effects_for_layer(0);
    }
    if (portrait_textures[1] && show_character_panel[1]) {
        portrait_images[1].render(640.0f, 0.0f);
        selected_effects[1]->render_effects_for_layer(1);
    }
    for (int player = 0; player < 2; ++player) {
        if (show_character_panel[player]) {
            const SelectCursor2D &cursor = character_cursors[player];
            int selected = cursor.horizontal.selection + 4 * cursor.vertical.selection;
            cursor_images[player].render(character_cell_anchors[selected]->position_x, character_cell_anchors[selected]->position_y);
            int character = select_character_grid_ids[selected];
            if (character != RANDOM_CHARACTER_ID)
                character_name_tiles.render(character_name_anchors[player]->position_x,
                                            character_name_anchors[player]->position_y, 0,
                                            character);
            else
                random_name_image.render(character_name_anchors[player]->position_x, character_name_anchors[player]->position_y);
        }
    }
    character_design.render_through(CharacterDesignBeforeProfileNames);
    for (int player = 0; player < 2; ++player) {
        if (show_character_panel[player] && player_info_anchors[player]->enabled)
            player_name_sprites[player]->render(
                static_cast<float>(player_info_anchors[player]->position_x + 88.0),
                static_cast<float>(player_info_anchors[player]->position_y + 10.0));
    }
    character_design.render();
    if (stage_panel_alpha) {
        draw_profile_overlay(stage_panel_alpha);
        g_renderer.draw_rect(0.0f,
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
    g_renderer.set_sampler_filter(D3DFilterPoint);
    guides[0].render();
    guides[1].render();
    g_renderer.finish_frame();
    return true;
}
} // namespace th105
