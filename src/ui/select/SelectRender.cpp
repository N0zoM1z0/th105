#include "ui/select/SelectConstructor.hpp"
#include "ui/design/DesignObjects.hpp"
#include "ui/menu/MenuCursor.hpp"
#include "engine/RenderModeManager.hpp"
#include <math.h>
namespace th105 {
extern "C" const int select_character_ids_61c8[];
void __cdecl draw_profile_overlay(unsigned char alpha);
struct SelectRenderEffectView {
    virtual void slot00(); virtual void slot04(); virtual void slot08();
    virtual void slot0c(); virtual void slot10(); virtual void slot14();
    virtual void render_side_18(int side);
};

bool CSelect::render()
{
    if (!g_render_mode_manager.begin_frame())
        return false;
    g_render_mode_manager.set_mode(2);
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
        reinterpret_cast<SelectRenderEffectView *>(selected_effects_1954[0])->render_side_18(0);
    }
    if (extra_textures[1] && fields_090[1]) {
        extra_images[1].render(640.0f, 0.0f);
        reinterpret_cast<SelectRenderEffectView *>(selected_effects_1954[1])->render_side_18(1);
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
    if (guide_mix) {
        draw_profile_overlay(guide_mix);
        g_render_mode_manager.draw_rect(0.0f,
            static_cast<float>(background_anchor_2cc4->position_y - 6.0),
            640.0f, static_cast<float>(background_anchor_2cc4->position_y + 80.0 - 6.0),
            (static_cast<unsigned>(guide_mix) << 23) | 0xFFFFFF, 1);
        background_design.set_color(
            (static_cast<unsigned>(guide_mix) << 24) | 0xFFFFFF);
        for (int row = 0; row < 7; ++row) {
            int count = choice_count;
            int selected = (stage_cursor.selection + count + row - 3) % count;
            float distance = static_cast<float>(row - 3 + static_cast<double>(field_2d80));
            distance = static_cast<float>(distance * 80.0);
            float picture_x = background_anchor_2cc4->position_x;
            float picture_y = background_anchor_2cc4->position_y + distance;
            float name_x = background_anchor_2cc8->position_x;
            float name_y = background_anchor_2cc8->position_y + distance;
            float music_x = music_anchor->position_x;
            float music_y = music_anchor->position_y + distance;
            double alpha = (255.0 - static_cast<float>(fabs(distance))) *
                guide_mix / 255.0;
            if (alpha < 0.0)
                alpha = 0.0;
            unsigned color = (static_cast<unsigned>(static_cast<unsigned char>(alpha)) << 24) | 0xFFFFFF;
            picture_images[selected].set_color(color);
            name_images[selected].set_color(color);
            music_2cd0.set_color(color);
            picture_images[selected].render(picture_x, picture_y);
            name_images[selected].render(name_x, name_y);
            int alternate = row == 3 && variant_cursor.selection != 0 ? 1 : 0;
            music_2cd0.render(music_x, music_y, 0, selected + 15 * alternate);
        }
        double alpha = (1.0 - static_cast<float>(fabs(field_2d80))) * guide_mix;
        if (alpha < 0.0)
            alpha = 0.0;
        for (int i = 0; i < 3; ++i)
            slots_2cb8[i]->set_color((static_cast<unsigned>(static_cast<unsigned char>(alpha)) << 24) | 0xFFFFFF);
        background_design.render();
    }
    g_render_mode_manager.set_mode(1);
    guides[0].render();
    guides[1].render();
    g_render_mode_manager.finish_frame();
    return true;
}
} // namespace th105
