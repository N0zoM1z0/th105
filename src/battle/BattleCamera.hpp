#pragma once
#include <stddef.h>

class CSpriteEx;

namespace th105 {

// The battle camera at 0x006FBCC0 (methods 0x00426B80..0x00427320). Each
// frame compute_target frames the two tracked fighters, follow_target eases
// the view toward that target and derives the screen offset and viewport.
// Fighter events can pin the centre or the zoom, and attacks shake it.
// World y grows upward; center_y is the view's vertical lift (<= 0).
struct BattleCamera {
    BattleCamera();

    // Wanted view, recomputed by compute_target.
    float target_center_x;
    float target_center_y;
    float target_scale;
    // Screen translation for world coordinates.
    float offset_x;
    float offset_y;
    // Current view, eased toward the target; scale is the zoom in [0.5, 1].
    float scale;
    float center_x;
    float center_y;
    // Values the forced flags put in place of the computed target.
    float forced_center_x;
    float forced_center_y;
    float forced_scale;
    unsigned char center_x_forced;
    unsigned char center_y_forced;
    unsigned char scale_forced;
    unsigned char reserved_2f;
    // Shake: offset, the two phases in degrees and the decaying amplitude.
    float shake_x;
    float shake_y;
    float shake_phase_x;
    float shake_phase_y;
    float shake_amplitude;
    // The two fighters' positions.
    float *tracked_first_x;
    float *tracked_second_x;
    float *tracked_first_y;
    float *tracked_second_y;
    float midpoint_x;
    float midpoint_y;
    float viewport_left;
    float viewport_top;
    float viewport_right;
    float viewport_bottom;

    void compute_target();
    void follow_target();
    void track_positions(float *first_x, float *first_y, float *second_x, float *second_y);
    void reset_tracking(float *first_x, float *first_y, float *second_x, float *second_y);
    // 0x004271B0: translate and scale a sprite into the view.
    void apply_to_sprite(CSpriteEx *sprite);
    // 0x00427200: place a background layer moving at the given parallax.
    void place_background_sprite(CSpriteEx *sprite, float x_parallax, float y_parallax);
    void start_shake(float amplitude);
    char force_center_x(char enabled, float target);
    char force_center_y(char enabled, float target);
    char force_scale(char enabled, float target);
    // Jump to the target without easing.
    void snap_to_target();
};
typedef char BattleCamera_forced_center_x[offsetof(BattleCamera, forced_center_x) == 0x20 ? 1 : -1];
typedef char BattleCamera_shake_x[offsetof(BattleCamera, shake_x) == 0x30 ? 1 : -1];
typedef char BattleCamera_tracked_first_x[offsetof(BattleCamera, tracked_first_x) == 0x44 ? 1 : -1];
typedef char BattleCamera_tracked_second_y[offsetof(BattleCamera, tracked_second_y) == 0x50 ? 1 : -1];
typedef char BattleCamera_viewport_left[offsetof(BattleCamera, viewport_left) == 0x5c ? 1 : -1];
typedef char BattleCamera_size[sizeof(BattleCamera) == 0x6c ? 1 : -1];

extern BattleCamera g_battle_camera;

} // namespace th105
