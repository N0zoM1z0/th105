#include "battle/animation/PatResourceContracts.hpp"
#include "characters/Character.hpp"
#include "battle/BattleCamera.hpp"
#include "engine/RenderModeManager.hpp"

namespace th105 {

} // namespace th105

using namespace th105;

#define DX(value) static_cast<float>(((value) + g_battle_camera.offset_x) * g_battle_camera.scale)
#define DY(value) static_cast<float>(((value) + g_battle_camera.offset_y) * g_battle_camera.scale)
#define LINE(x1,y1,x2,y2,color) g_render_mode_manager.draw_line(DX(x1), DY(y1), DX(x2), DY(y2), color)

// 0x0045E950: outline the object's boxes (debug builds of the data).
void AttackObject::render_debug_geometry()
{
    const LocalAabb *box = attack_state.collision_box_ptr;
    if (box != 0) {
        LINE(box->left, box->top, box->right, box->top, 0xFF00FFFFu);
        LINE(box->right, box->top, box->right, box->bottom, 0xFF00FFFFu);
        LINE(box->right, box->bottom, box->left, box->bottom, 0xFF00FFFFu);
        LINE(box->left, box->bottom, box->left, box->top, 0xFF00FFFFu);
    }
    if (attack_state.collision_frame->group_b_collision_boxes.size() != 0) {
        for (int index = 0; index < attack_state.hurt_box_count; ++index) {
            const LocalAabb *box = &attack_state.hurt_boxes[index];
            if (box != 0) {
                const ShapeWords *quad = attack_state.hurt_box_shape_ptrs[index];
                if (quad != 0) {
                    const int ux = quad->x0;
                    const int uy = quad->y0;
                    const int vx = quad->x1;
                    const int vy = quad->y1;
                    LINE(box->left, box->top, box->left + ux, box->top + uy, 0xFF0000FFu);
                    LINE(box->left, box->top, box->left + vx, box->top + vy, 0xFF0000FFu);
                    LINE(box->right, box->bottom, box->right - ux, box->bottom - uy, 0xFF0000FFu);
                    LINE(box->right, box->bottom, box->right - vx, box->bottom - vy, 0xFF0000FFu);
                } else {
                    LINE(box->left, box->top, box->right, box->top, 0xFF0000FFu);
                    LINE(box->right, box->top, box->right, box->bottom, 0xFF0000FFu);
                    LINE(box->right, box->bottom, box->left, box->bottom, 0xFF0000FFu);
                    LINE(box->left, box->bottom, box->left, box->top, 0xFF0000FFu);
                }
            }
        }
    }
    if (attack_state.collision_frame->group_a_collision_boxes.size() +
            static_cast<unsigned>(attack_state.bounds != 0) != 0 &&
        attack_state.collision_result == 0 &&
        attack_state.remaining_hits > 0) {
        for (int index = 0; index < attack_state.attack_box_count; ++index) {
            const LocalAabb *box = &attack_state.attack_boxes[index];
            if (box != 0) {
                const ShapeWords *quad = attack_state.attack_box_shape_ptrs[index];
                if (quad != 0) {
                    const int ux = quad->x0;
                    const int uy = quad->y0;
                    const int vx = quad->x1;
                    const int vy = quad->y1;
                    LINE(box->left, box->top, box->left + ux, box->top + uy, 0xFFFF0000u);
                    LINE(box->left, box->top, box->left + vx, box->top + vy, 0xFFFF0000u);
                    LINE(box->right, box->bottom, box->right - ux, box->bottom - uy, 0xFFFF0000u);
                    LINE(box->right, box->bottom, box->right - vx, box->bottom - vy, 0xFFFF0000u);
                } else {
                    LINE(box->left, box->top, box->right, box->top, 0xFFFF0000u);
                    LINE(box->right, box->top, box->right, box->bottom, 0xFFFF0000u);
                    LINE(box->right, box->bottom, box->left, box->bottom, 0xFFFF0000u);
                    LINE(box->left, box->bottom, box->left, box->top, 0xFFFF0000u);
                }
            }
        }
    }
    Character *const owner = attack_state.owner_fighter;
    if (this == owner) {
        // A fighter's untech time as a bar under its feet.
        int width = owner->untech_time * facing;
        if (width >= 300)
            width = 300;
        g_render_mode_manager.draw_rect(
            static_cast<float>((position_x + g_battle_camera.offset_x) * g_battle_camera.scale),
            static_cast<float>((g_battle_camera.offset_y - position_y) * g_battle_camera.scale),
            static_cast<float>((width + position_x + g_battle_camera.offset_x) * g_battle_camera.scale),
            static_cast<float>((4.0 - position_y + g_battle_camera.offset_y) * g_battle_camera.scale),
            0xFFFF0000u, 1);
    }
}
#undef LINE
#undef DX
#undef DY
