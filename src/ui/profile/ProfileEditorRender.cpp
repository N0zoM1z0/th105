#include "ui/profile/ProfileMenu.hpp"
#include "ui/profile/ProfileMenuControllerRuntime.hpp"
#include "engine/RenderModeManager.hpp"
#include <cstring>
#include <windows.h>

namespace th105 {

void ProfileEditor168::render(float x, float y)
{
    ProfileMenuControllerRuntime &controller = g_profile_menu_controller;
    if (!controller.editing)
        return;

    const int cursor = controller.cursor_byte;
    const int composition_bytes = static_cast<int>(std::strlen(controller.composition_text));
    const int edit_bytes = static_cast<int>(std::strlen(controller.edit_text));
    const int composition_end = composition_bytes + cursor;
    const int display_bytes = edit_bytes > composition_end
        ? static_cast<int>(std::strlen(controller.edit_text))
        : composition_end;

    for (int index = 0; index < display_bytes; ++index) {
        const int left = static_cast<int>(x) + index * cell_size / 2;
        if (index >= cursor && index < composition_end) {
            const int top = static_cast<int>(y);
            RECT rect;
            SetRect(&rect, left, top, left + cell_size / 2, top + cell_size + 1);
            const int composition_index = index - cursor;
            unsigned color = 0;
            switch (controller.composition_attributes[composition_index]) {
            case ATTR_INPUT:
                color = 0xffffffffu;
                SetRect(&rect, left, top + cell_size, left + cell_size / 2, top + cell_size + 1);
                break;
            case ATTR_TARGET_CONVERTED:
                color = 0xff6060d0u;
                break;
            case ATTR_CONVERTED:
                color = 0xff808080u;
                break;
            case ATTR_TARGET_NOTCONVERTED:
                color = 0xff6060f0u;
                SetRect(&rect, left, top + cell_size, left + cell_size / 2, top + cell_size + 1);
                break;
            }
            if (color)
                g_render_mode_manager.draw_rect_int(reinterpret_cast<const int *>(&rect), color, 1);
            if (composition_texture)
                composition_tile.render(static_cast<float>(left), y, composition_index, 0);
        } else if (edit_texture) {
            edit_tile.render(static_cast<float>(left), y, index, 0);
        }
    }

    if (caret_blink_tick % 60 < 30) {
        RECT rect;
        SetRect(&rect,
            static_cast<int>(x) + cursor * cell_size / 2,
            static_cast<int>(y),
            static_cast<int>(x) + cursor * cell_size / 2 + 1,
            static_cast<int>(y) + cell_size + 1);
        g_render_mode_manager.draw_rect_int(reinterpret_cast<const int *>(&rect), 0xffffffffu, 1);
    }
}

} // namespace th105
