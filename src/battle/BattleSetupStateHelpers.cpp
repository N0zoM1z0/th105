#include "battle/collision/Collision.hpp"
#include "battle/fighter/FighterPhaseContext.hpp"
#include "BattleCamera.hpp"
#include "SharedBattleRuntime.hpp"

#include <math.h>

namespace th105 {

float __cdecl lookup_orientation_sine_quantized_abs(float phase);
float __cdecl lookup_orientation_cosine_quantized_abs(float phase);

// Static storage starts zeroed; pair setup supplies the live state later.
BattleCamera::BattleCamera()
{
}

void BattleCamera::compute_target()
{
    float horizontal_span = *tracked_first_x - *tracked_second_x;
    horizontal_span = static_cast<float>(fabs(horizontal_span));
    horizontal_span += 80.0;

    float vertical_span = *tracked_first_y - *tracked_second_y;
    vertical_span = static_cast<float>(fabs(vertical_span));
    if (vertical_span < 0.0f)
        vertical_span = 0.0f;
    if (horizontal_span < 640.0f)
        horizontal_span = 640.0f;

    float diagonal_squared = static_cast<float>(
        vertical_span * vertical_span * 1.5 * 1.5
        + horizontal_span * horizontal_span);
    float diagonal = static_cast<float>(sqrt(diagonal_squared));
    if (diagonal <= 0.0f)
        target_scale = 1.0f;
    target_scale = static_cast<float>(640.0 / diagonal);
    if (scale_forced)
        target_scale = forced_scale;
    if (target_scale < 0.5f)
        target_scale = 0.5f;
    else if (target_scale > 1.0f)
        target_scale = 1.0f;

    if (center_x_forced)
        target_center_x = forced_center_x;
    else
        target_center_x = static_cast<float>((*tracked_first_x + *tracked_second_x) * 0.5);
    if (target_center_x > 960.0)
        target_center_x = 960.0f;

    double horizontal_limit = 640.0 / target_scale * 0.5;
    if (target_center_x < horizontal_limit)
        target_center_x = horizontal_limit;

    float scaled_height = (scale - 0.5f) * 2.0;
    float *first_y = tracked_first_y;
    float *second_y = tracked_second_y;
    if (center_y_forced) {
        target_center_y = -forced_center_y * scaled_height;
        if (target_center_y < scaled_height * -420.0)
            target_center_y = static_cast<float>(scaled_height * -420.0);
    } else {
        float upper_fighter = *first_y < *second_y
            ? *first_y : *second_y;
        float separation = *first_y - *second_y;
        separation = static_cast<float>(fabs(separation));
        target_center_y = static_cast<float>(
            -separation * 0.2f * scaled_height);
        if (upper_fighter > 270.0f)
            target_center_y = -upper_fighter * scaled_height;
        if (target_center_y < scaled_height * -420.0)
            target_center_y = static_cast<float>(scaled_height * -420.0);
    }

    midpoint_x = static_cast<float>((*tracked_first_x + *tracked_second_x) * 0.5);
    midpoint_y = 0.5f * (*second_y + *first_y);
}

void BattleCamera::follow_target()
{
    if (scale > target_scale) {
        scale = static_cast<float>(
            scale - ((scale - target_scale) / 5.0 + 0.002f));
        if (target_scale > scale)
            scale = target_scale;
    } else if (scale < target_scale) {
        scale = static_cast<float>(
            scale - ((scale - target_scale) / 80.0 - 0.002f));
        if (target_scale < scale)
            scale = target_scale;
    }
    if (scale > 1.0f)
        scale = 1.0f;
    else if (scale < 0.5f)
        scale = 0.5f;

    if (center_x < target_center_x) {
        center_x = static_cast<float>(
            center_x - ((center_x - target_center_x) / 30.0 - 5.0));
        if (target_center_x < center_x)
            center_x = target_center_x;
    } else {
        center_x = static_cast<float>(
            center_x - ((center_x - target_center_x) / 30.0 + 5.0));
        if (target_center_x > center_x)
            center_x = target_center_x;
    }

    double horizontal_limit = 640.0 / scale * 0.5;
    if (center_x > 1280.0 - horizontal_limit)
        center_x = static_cast<float>(1280.0 - horizontal_limit);
    if (center_x < horizontal_limit)
        center_x = horizontal_limit;

    float scaled_height = (scale - 0.5f) * 2.0;
    if (center_y_forced) {
        if (center_y < target_center_y) {
            center_y = static_cast<float>(
                center_y - ((center_y - target_center_y) / 10.0 - 1.0));
            if (target_center_y < center_y)
                center_y = target_center_y;
        } else {
            center_y = static_cast<float>(
                center_y - ((center_y - target_center_y) / 10.0 + 1.0));
            if (target_center_y > center_y)
                center_y = target_center_y;
        }
    } else if (center_y < target_center_y) {
        center_y = static_cast<float>(
            center_y - ((center_y - target_center_y) / 20.0 - 1.0));
        if (target_center_y < center_y)
            center_y = target_center_y;
    } else {
        float upper_fighter = *tracked_first_y < *tracked_second_y
            ? *tracked_first_y : *tracked_second_y;
        if (upper_fighter > 270.0f) {
            center_y = static_cast<float>(
                center_y - ((center_y - target_center_y) / 10.0 + 1.0));
            if (target_center_y > center_y)
                center_y = target_center_y;
        } else {
            center_y = static_cast<float>(
                center_y - ((center_y - target_center_y) / 30.0 + 1.0));
            if (target_center_y > center_y)
                center_y = target_center_y;
        }
    }

    double vertical_limit = scaled_height * -420.0;
    if (center_y < vertical_limit)
        center_y = vertical_limit;
    else if (center_y > 0.0f)
        center_y = 0.0f;

    if (shake_amplitude >= 1.0f) {
        shake_x = lookup_orientation_cosine_quantized_abs(shake_phase_x) * shake_amplitude;
        shake_y = lookup_orientation_sine_quantized_abs(shake_phase_y) * shake_amplitude;
        shake_phase_x = static_cast<float>(shake_phase_x + 83.0);
        if (shake_phase_x >= 360.0f)
            shake_phase_x = static_cast<float>(shake_phase_x - 360.0);
        shake_phase_y = static_cast<float>(shake_phase_y + 107.0);
        if (shake_phase_y >= 360.0f)
            shake_phase_y = static_cast<float>(shake_phase_y - 360.0);
        shake_amplitude = static_cast<float>(shake_amplitude * 0.949999988079071);
        if (shake_amplitude < 1.0f) {
            shake_amplitude = 0.0f;
            shake_x = 0.0f;
            shake_y = 0.0f;
        }
    }

    offset_x = static_cast<float>(
        320.0 / scale - (shake_x + center_x));
    offset_y = static_cast<float>(
        420.0 / scale - (shake_y + center_y));
    viewport_left = -offset_x;
    viewport_right = static_cast<float>(640.0 / scale - offset_x);
    viewport_top = offset_y;
    viewport_bottom = static_cast<float>(offset_y - 480.0 / scale);
}

void BattleCamera::track_positions(
    float *first_x,
    float *first_y,
    float *second_x,
    float *second_y)
{
    tracked_first_x = first_x;
    tracked_first_y = first_y;
    tracked_second_x = second_x;
    tracked_second_y = second_y;
}

void BattleCamera::reset_tracking(
    float *first_x,
    float *first_y,
    float *second_x,
    float *second_y)
{
    shake_x = 0.0f;
    shake_y = 0.0f;
    center_x_forced = 0;
    shake_amplitude = 0.0f;
    center_y_forced = 0;
    shake_phase_x = 0.0f;
    scale_forced = 0;
    shake_phase_y = 0.0f;
    scale = 1.0f;
    tracked_first_x = first_x;
    tracked_first_y = first_y;
    tracked_second_x = second_x;
    tracked_second_y = second_y;

    compute_target();
    center_x = target_center_x;
    center_y = target_center_y;
    scale = target_scale;
    compute_target();
    follow_target();
}

void PracticeSettings::reset()
{
    unread_first_tail_flag = 0;
    unread_last_tail_flag = 0;
    versus_refill = 0;
    weather_locked = 0;
    dummy_guard_start_allowed = 0;
    weather_choice = 0;
    dummy_stance = PracticeStanceStand;
    unread_reset_flag = 1;
    dummy_spirit_fifths = 5;
    dummy_movement = PracticeMoveStill;
    guard_policy = PracticeGuardOff;
    counter_hit_policy = PracticeCounterHitNormal;
    air_recovery = PracticeRecoveryOff;
}

unsigned char FighterPhaseContext::finish_fighter_slot_setup(int slot)
{
    if (active_slots[slot])
        return 1;
    if (owned_slots[slot]) {
        active_slots[slot] = 1;
        rebuild_active_fighters();
        return 1;
    }
    return 0;
}


} // namespace th105
