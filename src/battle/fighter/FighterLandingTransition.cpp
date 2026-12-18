#include <stddef.h>

#include "battle/BattleBackgroundLayout.hpp"
#include "characters/Character.hpp"

namespace th105 {


float __fastcall stage_surface_height_at_x(::AnimationObject *object);
int __fastcall is_y_at_or_below_stage_surface(Character *fighter);
void dispatch_indexed_event(unsigned index);

unsigned char Character::resolve_stage_surface_landing_transition()
{
    Character *const fighter = this;
    if (static_cast<unsigned char>(is_y_at_or_below_stage_surface(fighter)))
        return 0;

    if (static_cast<double>(position_y) - stage_surface_height_at_x(fighter) <= 5.0
        || current_action == 98 || current_action == 99) {
        position_y = stage_surface_height_at_x(fighter);
        return 0;
    }

    if (current_action >= 50 && current_action <= 149) {
        rotation_z = 0.0f;
        attack_state.hit_velocity_y = 0.0f;
        attack_state.hit_velocity_x = -velocity_x;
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

int Character::has_crossed_stage_surface_while_descending()
{
    Character *const fighter = this;
    return static_cast<double>(position_y) <= stage_surface_height_at_x(fighter)
        && velocity_y < 0.0f;
}



void Character::dispatch_indexed_event_member(unsigned index)
{
    dispatch_indexed_event(index);
}

} // namespace th105

void AttackObject::publish_battle_layout_scalar(float value)
{
    th105::g_battle_background_layout.set_runtime_scalar(value);
}
