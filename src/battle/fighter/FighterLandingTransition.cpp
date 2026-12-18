#include <stddef.h>

#include "battle/BattleBackgroundLayout.hpp"

namespace th105 {

class Character;

float __fastcall stage_surface_height_at_x(Character *fighter);
int __fastcall is_y_at_or_below_stage_surface(Character *fighter);
void dispatch_indexed_event(unsigned index);

class FighterLandingTransitionView {
public:
    virtual void scalar_delete_slot_00();
    virtual void virtual_slot_04();
    virtual void set_action(int action_id);

    unsigned char resolve_stage_surface_landing_transition();
    int has_crossed_stage_surface_while_descending();
    void publish_battle_layout_scalar(float value);
    void dispatch_indexed_event_member(unsigned index);

    unsigned char unknown_004[0xe8];
    float position_x;
    float position_y;
    float velocity_x;
    float velocity_y;
    float acceleration_x;
    float acceleration_y;
    signed char facing;
    unsigned char unknown_105[0x27];
    float rotation_z;
    unsigned char unknown_130[0x0c];
    short current_action;
    unsigned char unknown_13e[0x4e];
    float hit_velocity_x;
    float hit_velocity_y;
};

typedef char FighterLanding_y_offset[
    offsetof(FighterLandingTransitionView, position_y) == 0xf0 ? 1 : -1];
typedef char FighterLanding_velocity_x_offset[
    offsetof(FighterLandingTransitionView, velocity_x) == 0xf4 ? 1 : -1];
typedef char FighterLanding_velocity_y_offset[
    offsetof(FighterLandingTransitionView, velocity_y) == 0xf8 ? 1 : -1];
typedef char FighterLanding_acceleration_y_offset[
    offsetof(FighterLandingTransitionView, acceleration_y) == 0x100 ? 1 : -1];
typedef char FighterLanding_angle_offset[
    offsetof(FighterLandingTransitionView, rotation_z) == 0x12c ? 1 : -1];
typedef char FighterLanding_action_offset[
    offsetof(FighterLandingTransitionView, current_action) == 0x13c ? 1 : -1];
typedef char FighterLanding_response_x_offset[
    offsetof(FighterLandingTransitionView, hit_velocity_x) == 0x18c ? 1 : -1];
typedef char FighterLanding_response_y_offset[
    offsetof(FighterLandingTransitionView, hit_velocity_y) == 0x190 ? 1 : -1];

unsigned char FighterLandingTransitionView::resolve_stage_surface_landing_transition()
{
    Character *const fighter = reinterpret_cast<Character *>(this);
    if (static_cast<unsigned char>(is_y_at_or_below_stage_surface(fighter)))
        return 0;

    if (static_cast<double>(position_y) - stage_surface_height_at_x(fighter) <= 5.0
        || current_action == 98 || current_action == 99) {
        position_y = stage_surface_height_at_x(fighter);
        return 0;
    }

    if (current_action >= 50 && current_action <= 149) {
        rotation_z = 0.0f;
        hit_velocity_y = 0.0f;
        hit_velocity_x = -velocity_x;
        set_action(71);
        rotation_z = 0.0f;
        acceleration_y = 0.5f;
        return 1;
    }

    if (current_action >= 700 && current_action <= 799) {
        rotation_z = 0.0f;
        acceleration_y = 0.5f;
        set_action(704);
        rotation_z = 0.0f;
        velocity_y = 0.0f;
        acceleration_y = 0.5f;
        if (velocity_x > 10.0f)
            velocity_x = 10.0f;
        if (velocity_x < -10.0f)
            velocity_x = -10.0f;
        return 1;
    }

    velocity_y = 0.0f;
    acceleration_y = 0.5f;
    rotation_z = 0.0f;
    if (velocity_x > 10.0f)
        velocity_x = 10.0f;
    if (velocity_x < -10.0f)
        velocity_x = -10.0f;
    acceleration_y = 0.5f;
    set_action(9);
    return 1;
}

int FighterLandingTransitionView::has_crossed_stage_surface_while_descending()
{
    Character *const fighter = reinterpret_cast<Character *>(this);
    return static_cast<double>(position_y) <= stage_surface_height_at_x(fighter)
        && velocity_y < 0.0f;
}


void FighterLandingTransitionView::publish_battle_layout_scalar(float value)
{
    g_battle_background_layout.set_runtime_scalar(value);
}

void FighterLandingTransitionView::dispatch_indexed_event_member(unsigned index)
{
    dispatch_indexed_event(index);
}

} // namespace th105
