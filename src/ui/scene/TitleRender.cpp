#include "ui/design/UiPrimitives.hpp"
#include "ui/design/DesignObjects.hpp"
#include "ui/scene/TitleScene.hpp"
#include "engine/RenderModeManager.hpp"
namespace th105 {
float __cdecl lookup_orientation_cosine(int angle);

bool CTitle::render()
{
    if (!g_render_mode_manager.begin_frame())
        return false;
    design.render();
    g_render_mode_manager.set_sampler_filter(D3DFilterLinear);
    lookup_orientation_cosine(2 * menu_item_wave_counter);
    unsigned char green = static_cast<unsigned char>(
        static_cast<int>(lookup_orientation_cosine(2 * menu_item_wave_counter) * 70.0 + 185.0));
    unsigned char blue = static_cast<unsigned char>(
        static_cast<int>(lookup_orientation_cosine(2 * menu_item_wave_counter) * 70.0 + 185.0));
    color_a4.set_color(0xffff0000u | (static_cast<unsigned int>(green) << 8) | blue);
    color_a4.set_scale(1.5f, 1.0f);
    int selected = cursor.selection;
    ::CDesignObjectBase *item = menu_items[selected];
    color_a4.render(menu_item_wave_offsets[selected] + item->position_x,
                    static_cast<float>(item->position_y + 4.0));
    for (int i = 0; i < 12; ++i) {
        color_138.render(menu_item_wave_offsets[i] + menu_items[i]->position_x, menu_items[i]->position_y, 0, i);
    }
    g_render_mode_manager.set_sampler_filter(D3DFilterPoint);
    g_render_mode_manager.finish_frame();
    return true;
}
}
