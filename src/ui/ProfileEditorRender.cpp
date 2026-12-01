#include "ui/ProfileMenu.hpp"
#include "ui/ProfileMenuControllerRuntime.hpp"
#include "engine/RenderModeManager.hpp"
#include <cstring>
#include <windows.h>

namespace th105 {

void ProfileEditor168::render(float x, float y)
{
    ProfileMenuControllerRuntime &controller = g_profile_menu_controller;
    if (!controller.mode_a0f)
        return;

    const int cursor = controller.cursor_a10;
    const int comp_len = static_cast<int>(std::strlen(controller.composition_808));
    const int prim_len = static_cast<int>(std::strlen(controller.primary_008));
    const int composition_end = comp_len + cursor;
    const int display_length = prim_len > composition_end
        ? static_cast<int>(std::strlen(controller.primary_008))
        : composition_end;

    for (int index = 0; index < display_length; ++index) {
        const int left = static_cast<int>(x) + index * width_154 / 2;
        if (index >= cursor && index < composition_end) {
            const int top = static_cast<int>(y);
            RECT rect;
            SetRect(&rect, left, top, left + width_154 / 2, top + width_154 + 1);
            const int composition_index = index - cursor;
            unsigned color = 0;
            switch (controller.attributes_908[composition_index]) {
            case 0:
                color = 0xffffffffu;
                SetRect(&rect, left, top + width_154, left + width_154 / 2, top + width_154 + 1);
                break;
            case 1:
                color = 0xff6060d0u;
                break;
            case 2:
                color = 0xff808080u;
                break;
            case 3:
                color = 0xff6060f0u;
                SetRect(&rect, left, top + width_154, left + width_154 / 2, top + width_154 + 1);
                break;
            }
            if (color)
                g_render_mode_manager.draw_rect_int(reinterpret_cast<const int *>(&rect), color, 1);
            if (texture_secondary_004)
                secondary_tile_0b0.render(static_cast<float>(left), y, composition_index, 0);
        } else if (texture_primary_000) {
            primary_tile_00c.render(static_cast<float>(left), y, index, 0);
        }
    }

    if (state_160 % 60 < 30) {
        RECT rect;
        SetRect(&rect,
            static_cast<int>(x) + cursor * width_154 / 2,
            static_cast<int>(y),
            static_cast<int>(x) + cursor * width_154 / 2 + 1,
            static_cast<int>(y) + width_154 + 1);
        g_render_mode_manager.draw_rect_int(reinterpret_cast<const int *>(&rect), 0xffffffffu, 1);
    }
}

} // namespace th105
