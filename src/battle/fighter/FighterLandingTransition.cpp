#include <stddef.h>
#include "audio/IndexedSoundEvents.hpp"

#include "battle/BattleCamera.hpp"
#include "characters/Character.hpp"
#include "characters/FighterCommandBits.hpp"

namespace th105 {


float __fastcall stage_surface_height_at_x(::AnimationObject *object);
int __fastcall is_y_at_or_below_stage_surface(::AnimationObject *object);

unsigned char Character::resolve_stage_surface_landing_transition()
{
    Character *const fighter = this;
    if (static_cast<unsigned char>(is_y_at_or_below_stage_surface(fighter)))
        return 0;

    if (static_cast<double>(position_y) - stage_surface_height_at_x(fighter) <= 5.0
        || current_action == FighterKnockedDown || current_action == FighterDefeated) {
        position_y = stage_surface_height_at_x(fighter);
        return 0;
    }

    if (current_action >= FighterHitReactionFirst && current_action <= FighterHitReactionLast) {
        rotation_z = 0.0f;
        attack_state.hit_velocity_y = 0.0f;
        attack_state.hit_velocity_x = -velocity_x;
        set_action(FighterAirHitLaunched);
        rotation_z = 0.0f;
        acceleration_y = 0.5f;
        return 1;
    }

    if (current_action >= FighterStoryIdle && current_action <= FighterStoryReturnLeft) {
        rotation_z = 0.0f;
        acceleration_y = 0.5f;
        set_action(FighterStoryFall);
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
    set_action(FighterFall);
    return 1;
}




} // namespace th105

void AttackObject::publish_battle_layout_scalar(float value)
{
    th105::g_battle_camera.start_shake(value);
}

void AnimationObject::dispatch_indexed_event_member(unsigned index)
{
    th105::dispatch_indexed_event(index);
}

int AnimationObject::has_crossed_stage_surface_while_descending()
{
    return static_cast<double>(position_y) <= th105::stage_surface_height_at_x(this)
        && velocity_y < 0.0f;
}
