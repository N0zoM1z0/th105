#include "AnimationAuxiliarySprite.hpp"
#include "BattleRenderHelpers.hpp"
#include "engine/RenderModeManager.hpp"

namespace th105 {

extern unsigned char g_battle_render_pass;

void AuxiliarySpriteRuntimeView::render_auxiliary()
{
    if (g_battle_render_pass > 250) {
        g_battle_render_pass = 0;
        g_render_mode_manager.apply_render_mode(4, 0);
    }
    g_render_mode_manager.apply_render_mode(1, 1);
    g_render_mode_manager.apply_render_mode(
        2, static_cast<unsigned char>(g_battle_render_pass + 2));

    sprite.reset_transform();
    sprite.scale_x(static_cast<float>(facing));

    float const scale_y = field_fc;
    float const pivot_y = frame_y_f4;
    sprite.scale_x(
        field_f8, static_cast<float>(facing) * frame_x_f0);
    sprite.scale_y(scale_y, pivot_y);
    sprite.scale_z(1.0f, 0.0f);
    sprite.rotate_xyz(
        0.0f, 0.0f, static_cast<float>(facing) * angle_100,
        frame_x_f0 * static_cast<float>(facing), frame_y_f4, 0.0f);
    sprite.translate(
        x_e8 - static_cast<float>(facing) * frame_x_f0,
        -y_ec - frame_y_f4, 0.0f);

    g_battle_background_layout.transform_sprite(&sprite);
    sprite.finalize_render();
    g_render_mode_manager.apply_render_mode(
        3, static_cast<unsigned char>(g_battle_render_pass + 1));
}

} // namespace th105
