#include "characters/FighterCommandBits.hpp"
#include "battle/collision/CollisionResults.hpp"
#include "characters/RosterObjectPools.hpp"
#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)
#include "characters/CharacterObject.hpp"
#include "ReimuObject.hpp"
#include "Reimu.hpp"
#include <math.h>
#include "characters/reimu/ReimuActions.hpp"
#include "audio/SystemSounds.hpp"
#include "battle/BattleState.hpp"
#include "battle/StageGeometry.hpp"
#include "battle/collision/OutcomeRandom.hpp"
#include "engine/AngleAtan2.hpp"
#include "engine/AngleLookup.hpp"
#include "engine/Mt19937.hpp"

typedef char ReimuTimedObjectSkillOffset[offsetof(Reimu, skill_levels) + 9 == 0x60d ? 1 : -1];

namespace th105 {

// View of 0x00465190 that passes full-width argument slots.
class ReimuObjectOwnerSpawnView {
public:
    int spawn_owned_object_via_manager(int action, float x, float y, int facing, int variant,
                                       const float *params, int param_count);
};

static __forceinline void retire_sequence_effect(ReimuObject &object)
{
    // TRANSITIONAL: keep the 801/811 retire pair distinct from action 800's tail.
    _ReadWriteBarrier();
    --object.active;
}

} // namespace th105
using namespace th105;
// 0x00496540: per-frame behaviour of each ReimuObject action.
void ReimuObject::update_action()
{
    switch (current_action) {
    case ReimuObjectShotB:
        if (attack_state.collision_result == th105::CollisionClashOverpowered) {
            --active;
            return;
        }
        if (sequence_index == 0 && scatter_if_owner_hit(ScatterOnOwnerHit, 0, 3)) {
            --active;
            return;
        }
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 0) {
            replace_secondary_animation(993, 10.0f, 10, 1, RenderBlendAdditive);
            attack_state.remaining_hits = 1;
            count_0 = 0;
        }
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 1) {
            scale_x = 2.0f;
            scale_y = scale_x;
        }
        if (sequence_index == 0) {
            ++count_0;
            rotation_z = spawn_params[SpawnParamHeading];
            set_velocity_polar(spawn_params[SpawnParamHeading],
                               spawn_params[SpawnParamSpeed] + count_0 * 0.1f);
        }
        if (sequence_index < 2) {
            position_x += facing * velocity_x;
            position_y += velocity_y;
        }
        if (sequence_index == 1) {
            scale_x += 0.1f;
            scale_y *= 0.65f;
            if (color_alpha >= 5) {
                color_alpha -= 5;
            } else {
                color_alpha = 0;
                --active;
                return;
            }
        }
        if (sequence_index == 2) {
            scale_x += 0.4f;
            scale_y += 0.4f;
            if (color_alpha >= 25) {
                color_alpha -= 25;
            } else {
                color_alpha = 0;
                --active;
                return;
            }
        }
        if (attack_state.collision_result != 0 && sequence_index == 0) {
            release_secondary_animation_renderer();
            next_sequence_block();
            float params[3] = {-rotation_z, 0.0f, 2.0f};
            reinterpret_cast<ReimuObjectOwnerSpawnView *>(owner_character)
                ->spawn_owned_object_via_manager(ReimuObjectShotB, position_x, position_y,
                                                 static_cast<unsigned char>(facing), 1, params, 3);
            return;
        }
        if (position_x > 1380.0 || position_x < -100.0 || position_y > 1000.0 ||
            position_y < -120.0) {
            --active;
            return;
        }
        if (advance_animation())
            --active;
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 2)
            --active;
        return;

    case ReimuObjectShotC:
        if (position_x > 1380.0 || position_x < -100.0 || position_y > 1000.0 ||
            position_y < -240.0 ||
            attack_state.collision_result == th105::CollisionClashOverpowered ||
            (sequence_index < 2 && scatter_if_owner_hit(ScatterOnOwnerHit, 3, 8))) {
            --active;
            return;
        }
        rotation_z += 18.0;
        switch (sequence_index) {
        case 0:
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            if (scale_x < 1.0) {
                scale_x += 0.1f;
                scale_y += 0.1f;
            } else {
                scale_x = 1.0f;
                scale_y = scale_x;
                next_sequence_block();
            }
            break;
        case 1:
            spawn_params[SpawnParamSpeed] += 0.35f;
            if (spawn_params[SpawnParamSelector3] == 0.0f)
                flag_4 = 1;
            if (flag_4 == 0) {
                turn_heading_toward_related(0.0f, 2.5f, 100.0f);
                if (sequence_time % 5 == 0) {
                    float params[3] = {rotation_z, 0.0f, 3.0f};
                    spawn_unparented_related_object(ReimuObjectShotC, position_x, position_y,
                                                    facing, 1, params, 3);
                }
            } else {
                turn_heading_toward_related(0.0f, 0.5f, 100.0f);
            }
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            if (attack_state.collision_result != 0) {
                spawn_params[SpawnParamSpeed] = 2.0f;
                ++count_2;
                if (count_projectile_graze(10)) {
                    select_sequence(2);
                    return;
                }
                if (attack_state.collision_result == 0)
                    count_2 = 0;
                if (attack_state.remaining_hits == 0) {
                    select_sequence(2);
                    return;
                }
                if (count_2 > 5) {
                    count_2 = 0;
                    attack_state.collision_result = 0;
                }
            }
            if (sequence_time > 60)
                next_sequence_block();
            break;
        case 2:
            velocity_x = 0.0f;
            velocity_y = velocity_x;
            if (color_alpha >= 10) {
                color_alpha -= 10;
                scale_x += 0.15f;
                scale_y += 0.15f;
            } else {
                color_alpha = 0;
                --active;
            }
            break;
        case 3:
            velocity_x = 0.0f;
            velocity_y = velocity_x;
            if (color_alpha >= 15) {
                color_alpha -= 15;
                scale_x += 0.1f;
                scale_y += 0.1f;
            } else {
                color_alpha = 0;
                --active;
            }
            break;
        }
        position_x += facing * velocity_x;
        position_y += velocity_y;
        if (advance_animation())
            --active;
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 2) {
            retire_sequence_effect(*this);
            return;
        }
        return;

    case 804:
        if (attack_state.collision_result == th105::CollisionClashOverpowered ||
            (sequence_index < 2 && scatter_if_owner_hit(ScatterOnOwnerHit, 0, 5))) {
            --active;
            return;
        }
        if (sequence_index == 0) {
            if (sequence_time == 0 && frame_timer == 0 && frame_index == 0) {
                replace_secondary_animation(993, 4.0f, 30, 1, RenderBlendAdditive);
                count_0 = 0;
            }
            rotation_z = spawn_params[SpawnParamHeading];
            set_velocity_polar(spawn_params[SpawnParamHeading], 35.0f);
            count_projectile_graze(10);
            if (attack_state.collision_result == th105::CollisionHitConfirm ||
                attack_state.collision_result == th105::CollisionHitObject) {
                set_velocity_polar(spawn_params[SpawnParamHeading], 2.0f);
                ++count_0;
                if (count_0 > 3) {
                    count_0 = 0;
                    attack_state.collision_result = 0;
                }
            }
            if (attack_state.collision_result == th105::CollisionGuardContact ||
                attack_state.collision_result == th105::CollisionClashInterrupted) {
                select_sequence(2);
                attack_state.remaining_hits = 0;
                release_secondary_animation_renderer();
                velocity_x = 8.0 - (mt19937_next_u32() % 20u) * 0.1f;
                velocity_y = (mt19937_next_u32() % 25u) * 0.1f + 5.0;
            }
        }
        if (sequence_index == 1) {
            if (sequence_time == 0 && frame_timer == 0 && frame_index == 0) {
                replace_secondary_animation(993, 4.0f, 30, 1, RenderBlendAdditive);
                count_0 = 0;
            }
            rotation_z = spawn_params[SpawnParamHeading];
            set_velocity_polar(spawn_params[SpawnParamHeading], 35.0f);
            count_projectile_graze(10);
            if (attack_state.collision_result == th105::CollisionGuardContact ||
                attack_state.collision_result == th105::CollisionHitConfirm ||
                attack_state.collision_result == th105::CollisionHitObject) {
                set_velocity_polar(spawn_params[SpawnParamHeading], 2.0f);
                ++count_0;
                if (count_0 > 3) {
                    count_0 = 0;
                    attack_state.collision_result = 0;
                }
            }
            if ((attack_state.collision_result == th105::CollisionGuardContact ||
                 attack_state.collision_result == th105::CollisionClashInterrupted) &&
                attack_state.remaining_hits <= 0) {
                select_sequence(2);
                attack_state.remaining_hits = 0;
                release_secondary_animation_renderer();
                velocity_x = 8.0 - (mt19937_next_u32() % 20u) * 0.1f;
                velocity_y = (mt19937_next_u32() % 25u) * 0.1f + 5.0;
            }
        }
        if (sequence_index == 2) {
            velocity_y -= 0.25;
            if (position_y + velocity_y < 0.0)
                velocity_y = -velocity_y;
            rotation_z += 40.0;
            if (color_alpha >= 5) {
                color_alpha -= 5;
            } else {
                color_alpha = 0;
                --active;
                return;
            }
        }
        if (sequence_index < 2) {
            position_x += facing * velocity_x;
            position_y += velocity_y;
        }
        if (position_x > 1380.0 || position_x < -100.0 || position_y > 1000.0 ||
            position_y < -120.0) {
            --active;
            return;
        }
        if (advance_animation())
            --active;
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 2)
            --active;
        return;

    case ReimuObjectShot2B:
        if ((sequence_index == 0 && scatter_if_owner_hit(ScatterOnOwnerHit, 3, 10)) ||
            (sequence_index == 1 && scatter_if_owner_hit(ScatterOnOwnerHit, 0, 0))) {
            --active;
            return;
        }
        if (sequence_index == 0 || sequence_index == 1) {
            rotation_z += 10.0;
            if (count_projectile_graze(20))
                attack_state.remaining_hits = 0;
            if (sequence_time < 10 || attack_state.remaining_hits > 0) {
                velocity_x = 20.0f;
            } else {
                velocity_x -= 1.5;
                if (velocity_x < 1.5f) {
                    velocity_x = 1.5f;
                    if (color_alpha <= 15) {
                        --active;
                        return;
                    }
                    color_alpha -= 15;
                    attack_state.remaining_hits = 0;
                }
            }
        }
        position_x += facing * velocity_x;

    advance_and_retire_on_completion:
        if (!advance_animation())
            return;
        {
            --active;
            return;
        }

    case ReimuObjectShot2C:
        if (sequence_index == 0) {
            if (scatter_if_owner_hit(ScatterOnOwnerAirHit, 2, 5)) {
                --active;
                return;
            }
            velocity_y = 5.0f;
            rotation_z += 5.0;
            count_projectile_graze(0);
            if (sequence_time == 5 && position_y < 960.0) {
                float params[3] = {0.0f, 0.0f, 0.0f};
                spawn_unparented_related_object(ReimuObjectShot2C, position_x, position_y + 80.0,
                                                facing, 1, params, 3);
                params[SpawnParamVariant] = 1.0f;
                spawn_unparented_related_object(ReimuObjectShot2C, position_x, position_y + 80.0,
                                                facing, 1, params, 3);
            }
            if (sequence_time > 10) {
                if (color_alpha > 15) {
                    color_alpha -= 15;
                    attack_state.remaining_hits = 0;
                } else {
                    --active;
                    return;
                }
            }
        }
        if (sequence_index == 1) {
            velocity_y = 3.0f;
            rotation_z += 5.0;
            if (sequence_time > 10) {
                if (color_alpha > 15) {
                    color_alpha -= 15;
                    attack_state.remaining_hits = 0;
                } else {
                    --active;
                    return;
                }
            }
        }
        position_y += velocity_y;
        {
            if (advance_animation())
                --active;
            return;
        }

    case ReimuObjectHakureiAmulet:
        if (position_x > 1380.0 || position_x < -100.0 || position_y > 1000.0 ||
            position_y < -240.0 ||
            attack_state.collision_result == th105::CollisionClashOverpowered ||
            (sequence_index < 3 && scatter_if_owner_hit(ScatterOnOwnerHit, 2, 8))) {
            --active;
            return;
        }
        rotation_z += 18.0;
        if (sequence_index == 0) {
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            if (scale_x < 1.0) {
                scale_x += 0.1f;
                scale_y += 0.1f;
            } else {
                scale_x = 1.0f;
                scale_y = scale_x;
                next_sequence_block();
            }
        }
        if (sequence_index == 1) {
            spawn_params[SpawnParamSpeed] -= 1.5;
            if (spawn_params[SpawnParamSpeed] <= 0.0) {
                spawn_params[SpawnParamSpeed] = 0.0f;
                ++count_0;
                if (count_0 > 15) {
                    next_sequence_block();
                    return;
                }
            }
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            if (attack_state.collision_result != 0) {
                spawn_params[SpawnParamSpeed] = 2.0f;
                ++count_2;
                if (count_projectile_graze(20))
                    attack_state.remaining_hits = 0;
                if (attack_state.remaining_hits == 0 ||
                    attack_state.collision_result == th105::CollisionClashInterrupted) {
                    select_sequence(3);
                    return;
                }
                if (count_2 > 5) {
                    count_2 = 0;
                    attack_state.collision_result = 0;
                }
            }
        }
        if (sequence_index == 2) {
            spawn_params[SpawnParamSpeed] += 0.75;
            turn_heading_toward_related(0.0f, 2.0f, 100.0f);
            if (sequence_time % 5 == 0) {
                float params[3] = {rotation_z, 0.0f, 4.0f};
                spawn_unparented_related_object(ReimuObjectHakureiAmulet, position_x, position_y,
                                                facing, 1, params, 3);
            }
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            if (attack_state.collision_result != 0) {
                spawn_params[SpawnParamSpeed] = 2.0f;
                ++count_2;
                if (count_projectile_graze(20))
                    attack_state.remaining_hits = 0;
                if (attack_state.remaining_hits == 0 ||
                    attack_state.collision_result == th105::CollisionClashInterrupted) {
                    select_sequence(3);
                    return;
                }
                if (count_2 > 5) {
                    count_2 = 0;
                    attack_state.collision_result = 0;
                }
            }
            if (sequence_time > 60 || attack_state.remaining_hits <= 0)
                next_sequence_block();
        }
        if (sequence_index == 3) {
            velocity_x = 0.0f;
            velocity_y = velocity_x;
            if (color_alpha >= 10) {
                color_alpha -= 10;
                scale_x += 0.15f;
                scale_y += 0.15f;
            } else {
                color_alpha = 0;
                --active;
            }
        }
        if (sequence_index == 4) {
            velocity_x = 0.0f;
            velocity_y = velocity_x;
            if (color_alpha >= 15) {
                color_alpha -= 15;
                scale_x += 0.1f;
                scale_y += 0.1f;
            } else {
                color_alpha = 0;
                --active;
            }
        }
        position_x += facing * velocity_x;
        position_y += velocity_y;
        if (advance_animation())
            --active;
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 2)
            --active;
        return;

    case ReimuObjectYoukaiBuster:
        if (attack_state.collision_result == th105::CollisionClashOverpowered) {
            --active;
            return;
        }
        if (sequence_index == 0) {
            if (scatter_if_owner_hit(ScatterOnOwnerHit, 1, 4)) {
                --active;
                return;
            }
            if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 0) {
                replace_secondary_animation(990, 20.0f, 10, 1, RenderBlendAdditive);
                attack_state.remaining_hits = 1;
                work_short_0 = 0;
            }
            rotation_z = spawn_params[SpawnParamHeading];
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            if (count_projectile_graze(15))
                attack_state.remaining_hits = 0;
            if (sequence_time % 4 == 0) {
                float params[3] = {rotation_z, 5.0f, 5.0f};
                // Prepare facing and outgoing fields before the coordinate RNG calls.
                spawn_unparented_related_object(
                    ReimuObjectYoukaiBuster,
                    (static_cast<unsigned int>(selector_random_roll(32))) + position_x - 16.0,
                    (static_cast<unsigned int>(selector_random_roll(32))) + position_y - 16.0,
                    facing, 1, params, 3);
            }
            if (attack_state.remaining_hits == 0) {
                release_secondary_animation_renderer();
                select_sequence(2);
                scale_y = 2.0f;
                float params[3] = {0.0f, 0.0f, 3.0f};
                spawn_unparented_related_object(ReimuObjectYoukaiBuster, position_x, position_y,
                                                facing, 1, params, 3);
                params[SpawnParamHeading] = static_cast<unsigned int>(selector_random_roll(360));
                params[SpawnParamVariant] = 4.0f;
                spawn_unparented_related_object(ReimuObjectYoukaiBuster, position_x, position_y,
                                                facing, 1, params, 3);
                params[SpawnParamHeading] = static_cast<unsigned int>(selector_random_roll(360));
                params[SpawnParamVariant] = 4.0f;
                spawn_unparented_related_object(ReimuObjectYoukaiBuster, position_x, position_y,
                                                facing, 1, params, 3);
                return;
            }
            position_x += facing * velocity_x;
            position_y += velocity_y;
        }
        if (sequence_index == 1) {
            if (!parent_object) {
                --active;
                return;
            }
            rotation_z = parent_object->spawn_params[SpawnParamHeading];
            position_x = parent_object->position_x;
            position_y = parent_object->position_y;
            if (parent_object->sequence_index == 2) {
                retire_sequence_effect(*this);
                return;
            }
        }
        if (sequence_index == 2) {
            spawn_params[SpawnParamSpeed] -= 1.5;
            if (spawn_params[SpawnParamSpeed] < 2.0f)
                spawn_params[SpawnParamSpeed] = 2.0f;
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            position_x += facing * velocity_x;
            position_y += velocity_y;
            scale_x += 0.01f;
            scale_y *= 0.85f;
            if (scale_y < 0.02f) {
                --active;
                return;
            }
        }
        if (sequence_index == 3) {
            scale_x += 0.02f;
            scale_y = scale_x;
            if (color_green >= 40) {
                color_green -= 40;
            } else {
                color_green = 0;
                if (color_alpha >= 40) {
                    color_alpha -= 40;
                } else {
                    --active;
                    return;
                }
            }
        }
        if (sequence_index == 4) {
            if (color_green >= 40) {
                color_green -= 40;
            } else {
                color_green = 0;
                if (color_alpha >= 40) {
                    color_alpha -= 40;
                } else {
                    --active;
                    return;
                }
            }
        }
        if (sequence_index == 5) {
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            position_x += facing * velocity_x;
            position_y += velocity_y;
            scale_x += 0.02f;
            scale_y *= 0.95f;
            if (color_alpha > 10) {
                color_alpha -= 10;
            } else {
                --active;
                return;
            }
        }
        if (position_x > 1380.0 || position_x < -100.0 || position_y > 1000.0 ||
            position_y < -120.0) {
            --active;
            return;
        }
        if (advance_animation())
            --active;
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 2)
            --active;
        return;

    case ReimuObjectSpreadAmulet: {
        if (position_x > 1380.0 || position_x < -100.0 || position_y > 1000.0 ||
            position_y < -240.0 ||
            attack_state.collision_result == th105::CollisionClashOverpowered ||
            (sequence_index <= 1 && scatter_if_owner_hit(ScatterOnOwnerHit, 2, 8)) ||
            (sequence_index == 2 && scatter_if_owner_hit(ScatterOnOwnerHit, 0, 4))) {
            --active;
            return;
        }
        rotation_z += 18.0;
        switch (sequence_index) {
        case 0:
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            if (scale_x < 1.0) {
                scale_x += 0.1f;
                scale_y += 0.1f;
            } else {
                scale_x = 1.0f;
                scale_y = scale_x;
                next_sequence_block();
            }
            position_x += facing * velocity_x;
            position_y += velocity_y;
            break;
        case 1:
            spawn_params[SpawnParamSpeed] -= 1.5;
            if (spawn_params[SpawnParamSpeed] <= 0.0) {
                spawn_params[SpawnParamSpeed] = 0.0f;
                ++count_0;
                if (sequence_time % 3 == 0) {
                    float params[3] = {rotation_z, 0.0f, 3.0f};
                    spawn_unparented_related_object(ReimuObjectSpreadAmulet, position_x, position_y,
                                                    facing, 1, params, 3);
                }
                if (count_0 > 3) {
                    float params[4];
                    params[SpawnParamHeading] = spawn_params[SpawnParamHeading];
                    params[SpawnParamSpeed] = 0.0f;
                    params[SpawnParamVariant] = 3.0f;
                    spawn_unparented_related_object(ReimuObjectSpreadAmulet, position_x, position_y,
                                                    facing, 1, params, 3);
                    for (float sector = 0.0f; sector < 8.0f; sector = sector + 1.0) {
                        params[SpawnParamHeading] = spawn_params[SpawnParamHeading];
                        params[SpawnParamSpeed] = 0.0f;
                        params[SpawnParamVariant] = 2.0f;
                        params[SpawnParamHeading3] = sector * 45.0 + params[SpawnParamHeading];
                        spawn_unparented_related_object(ReimuObjectSpreadAmulet, position_x,
                                                        position_y, facing, 1, params, 4);
                    }
                    --active;
                    return;
                }
            }
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            count_projectile_graze(30);
            if (attack_state.collision_result != 0) {
                select_sequence(3);
                return;
            }
            position_x += facing * velocity_x;
            position_y += velocity_y;
            break;
        case 2:
            spawn_params[SpawnParamSpeed] += 0.5;
            if (sequence_time % 5 == 0) {
                float params[3] = {rotation_z, 0.0f, 4.0f};
                spawn_unparented_related_object(ReimuObjectSpreadAmulet, position_x, position_y,
                                                facing, 1, params, 3);
            }
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            velocity_x = lookup_orientation_cosine_quantized_abs(spawn_params[SpawnParamHeading3]) *
                             speed_0 +
                         velocity_x;
            velocity_y =
                lookup_orientation_sine_quantized_abs(spawn_params[SpawnParamHeading3]) * speed_0 +
                velocity_y;
            speed_0 -= 0.25;
            if (speed_0 < 0.0f)
                speed_0 = 0.0f;
            count_projectile_graze(3);
            if (attack_state.collision_result != 0) {
                select_sequence(3);
                return;
            }
            position_x += facing * velocity_x;
            position_y += velocity_y;
            break;
        case 3:
        case 4:
            if (color_alpha >= 15) {
                color_alpha -= 15;
                scale_x += 0.1f;
                scale_y += 0.1f;
            } else {
                color_alpha = 0;
                --active;
            }
            break;
        }
        if (advance_animation())
            --active;
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 2)
            --active;
        return;
    }

    case ReimuObjectKeiseijin:
        if (attack_state.collision_result == th105::CollisionClashOverpowered) {
            --active;
            return;
        }
        if (sequence_index == 0 && sequence_time == 15) {
            float params[3] = {0.0f, 0.0f, 4.0f};
            reinterpret_cast<ReimuObjectOwnerSpawnView *>(owner_character)
                ->spawn_owned_object_via_manager(ReimuObjectKeiseijin, position_x, position_y,
                                                 static_cast<unsigned char>(facing), 1, params, 3);
            owner_character->play_character_sound(5);
            {
                --active;
                return;
            }
        }
        if (sequence_index == 1) {
            scale_x = lookup_orientation_cosine_quantized_abs(sequence_time * 3.0) * 0.1f + scale_x;
            scale_y = lookup_orientation_cosine_quantized_abs(sequence_time * 3.0) * 0.1f + scale_y;
            if (color_alpha < 15) {
                color_alpha = 0;
                --active;
                return;
            }
            color_alpha -= 15;
        }
        if (sequence_index == 2 && sequence_time == 15) {
            select_sequence(1);
            return;
        }
        if (sequence_index == 0 || sequence_index == 2) {
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            position_x += facing * velocity_x;
            position_y -= velocity_y;
        }
        if ((sequence_index == 3 && (sequence_time > 120 || attack_state.remaining_hits == 0)) ||
            sequence_index == 4) {
            attack_state.remaining_hits = 0;
            if (color_alpha >= 10) {
                color_alpha -= 10;
            } else {
                color_alpha = 0;
                --active;
                return;
            }
            color_green -= 10;
            color_red -= 10;
        }
        if (sequence_index == 3) {
            if (scatter_if_owner_hit(ScatterOnOwnerAirHit, 5, 10)) {
                --active;
                return;
            }
            count_projectile_graze(0);
            if (attack_state.remaining_hits > 0) {
                if (attack_state.collision_result == th105::CollisionClashInterrupted ||
                    attack_state.collision_result == th105::CollisionClashResisted)
                    attack_state.collision_result = 0;
                if (attack_state.collision_result != 0) {
                    ++count_0;
                    if (count_0 >= 6) {
                        count_0 = 0;
                        attack_state.collision_result = 0;
                    }
                }
            }
        }
        if (sequence_index == 4 && sequence_time == 5) {
            float params[3] = {0.0f, 0.0f, 3.0f};
            reinterpret_cast<ReimuObjectOwnerSpawnView *>(owner_character)
                ->spawn_owned_object_via_manager(ReimuObjectKeiseijin, position_x, position_y,
                                                 static_cast<unsigned char>(facing), 1, params, 3);
        }
        if (position_x > 1380.0 || position_x < -100.0 || position_y > 1000.0 ||
            position_y < -120.0) {
            --active;
            return;
        }
        if (advance_animation())
            --active;
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 2)
            --active;
        return;

    case ReimuObjectKeibakujin:
        if (attack_state.collision_result == th105::CollisionClashOverpowered) {
            --active;
            return;
        }
        switch (sequence_index) {
        case 0:
            if (scatter_if_owner_hit(ScatterOnOwnerHit, 1, 5)) {
                --active;
                return;
            }
            if (count_0 == 0) {
                velocity_x += 2.5;
                if (sequence_time % 3 == 0) {
                    float params[3] = {0.0f, 0.0f, 3.0f};
                    spawn_unparented_related_object(ReimuObjectKeibakujin, position_x, position_y,
                                                    facing, 1, params, 3);
                }
                if (velocity_x > -1.0f)
                    velocity_x = -1.0f;
                if (color_alpha <= 235)
                    color_alpha += 20;
                else
                    color_alpha = 255;
                if (color_alpha == 255) {
                    attack_state.remaining_hits = 1;
                    count_0 = 1;
                }
            }
            if (count_0 == 1) {
                velocity_x += 2.5;
                if (velocity_x > -0.5f)
                    velocity_x = -0.5f;
                count_projectile_graze(0);
                if (attack_state.collision_result == th105::CollisionHitConfirm ||
                    (owner_character->current_action != ReimuSkillKeibakujin &&
                     owner_character->current_action != ReimuSkillKeibakujin + SkillStrong) ||
                    ((owner_character->current_action == ReimuSkillKeibakujin ||
                      owner_character->current_action == ReimuSkillKeibakujin + SkillStrong) &&
                     owner_character->sequence_index >= 3))
                    attack_state.remaining_hits = 0;
                count_recoverable_clash(0);
            }
            if (attack_state.remaining_hits == 0 && count_0 > 0) {
                if (count_0 == 1) {
                    velocity_x = 0.0f;
                    ++count_0;
                    float params[3] = {0.0f, 0.0f, 2.0f};
                    spawn_unparented_related_object(ReimuObjectKeibakujin, position_x, position_y,
                                                    facing, 1, params, 3);
                }
                if (color_alpha < 40) {
                    --active;
                    return;
                }
                color_alpha -= 40;
            }
            position_x += facing * velocity_x;
            break;
        case 4:
            if (scatter_if_owner_hit(ScatterOnOwnerHit, 1, 5)) {
                --active;
                return;
            }
            if (count_0 == 0) {
                if (velocity_y < 0.0f) {
                    velocity_y += 2.5;
                    if (velocity_y > -0.5f)
                        velocity_y = -0.5f;
                }
                if (velocity_y > 0.0f) {
                    velocity_y -= 2.5;
                    if (velocity_y < 0.5f)
                        velocity_y = 0.5f;
                }
                if (sequence_time % 3 == 0) {
                    float params[3] = {-rotation_z, 0.0f, 7.0f};
                    spawn_unparented_related_object(ReimuObjectKeibakujin, position_x, position_y,
                                                    facing, 1, params, 3);
                }
                if (color_alpha <= 235)
                    color_alpha += 20;
                else
                    color_alpha = 255;
                if (color_alpha == 255) {
                    attack_state.remaining_hits = 1;
                    count_0 = 1;
                }
            }
            if (count_0 == 1) {
                if (velocity_y < 0.0f) {
                    velocity_y += 2.5;
                    if (velocity_y > -1.0f)
                        velocity_y = -1.0f;
                }
                if (velocity_y > 0.0f) {
                    velocity_y -= 2.5;
                    if (velocity_y < 1.0f)
                        velocity_y = 1.0f;
                }
                count_projectile_graze(0);
                if (attack_state.collision_result == th105::CollisionHitConfirm ||
                    (owner_character->current_action != ReimuSkillKeibakujin &&
                     owner_character->current_action != ReimuSkillKeibakujin + SkillStrong) ||
                    ((owner_character->current_action == ReimuSkillKeibakujin ||
                      owner_character->current_action == ReimuSkillKeibakujin + SkillStrong) &&
                     owner_character->sequence_index >= 3))
                    attack_state.remaining_hits = 0;
                count_recoverable_clash(0);
            }
            if (attack_state.remaining_hits == 0 && count_0 > 0) {
                if (count_0 == 1) {
                    velocity_x = 0.0f;
                    ++count_0;
                    float params[3] = {-rotation_z, 0.0f, 6.0f};
                    spawn_unparented_related_object(ReimuObjectKeibakujin, position_x, position_y,
                                                    facing, 1, params, 3);
                }
                if (color_alpha < 40) {
                    --active;
                    return;
                }
                color_alpha -= 40;
            }
            position_y += velocity_y;
            break;
        case 2:
        case 6:
            scale_x += 0.02f;
            scale_y += 0.02f;
            if (color_alpha >= 10) {
                color_alpha -= 10;
            } else {
                color_alpha = 0;
                --active;
                return;
            }
            break;
        case 3:
        case 7:
            scale_x += 0.01f;
            scale_y += 0.01f;
            if (color_alpha >= 10) {
                color_alpha -= 10;
            } else {
                color_alpha = 0;
                --active;
                return;
            }
            color_green -= 10;
            color_red -= 10;
            break;
        }
        {
            if (advance_animation())
                --active;
            if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 4)
                --active;
            return;
        }

    case ReimuObjectJoochijin: {
        if (attack_state.collision_result == th105::CollisionClashOverpowered) {
            --active;
            return;
        }
        bool color_fade = false;
        switch (sequence_index) {
        case 0: {
            if (sequence_time >= 30) {
                const Character *target = attack_state.opponent;
                const float dx = target->position_x - position_x;
                if (fabs(dx) <= 120.0 && fabs(target->position_y - position_y) <= 10.0) {
                    select_sequence(6);
                    float params[3] = {0.0f, 0.0f, 4.0f};
                    spawn_parented_related_object(ReimuObjectJoochijin, position_x, position_y,
                                                  facing, 1, params, 3);
                    int remaining = 14;
                    do {
                        params[SpawnParamHeading] =
                            static_cast<unsigned int>(selector_random_roll(360));
                        params[SpawnParamSpeed] = static_cast<float>(static_cast<unsigned int>(
                                                      selector_random_roll(25))) +
                                                  15.0;
                        params[SpawnParamVariant] = 8.0f;
                        spawn_parented_related_object(ReimuObjectJoochijin, position_x, position_y,
                                                      facing, 1, params, 3);
                    } while (--remaining != 0);
                    return;
                }
                const int remainder = sequence_time % 30;
                if (remainder == 0 || remainder == 2 || remainder == 4) {
                    float params[3];
                    params[SpawnParamHeading] =
                        45.0 -
                        static_cast<float>(static_cast<unsigned int>(selector_random_roll(270)));
                    params[SpawnParamSpeed] = static_cast<unsigned int>(selector_random_roll(40));
                    params[SpawnParamVariant] = 3.0f;
                    const double origin_y = position_y + 50.0;
                    const double origin_x = position_x + 100.0;
                    reinterpret_cast<ReimuObjectOwnerSpawnView *>(owner_character)
                        ->spawn_owned_object_via_manager(
                            ReimuObjectJoochijin,
                            origin_x - static_cast<float>(
                                           static_cast<unsigned int>(selector_random_roll(200))),
                            origin_y - static_cast<float>(
                                           static_cast<unsigned int>(selector_random_roll(100))),
                            static_cast<unsigned char>(facing), 1, params, 3);
                }
            }

            if (sequence_time >= (owner_character->skill_levels[ReimuLevelJoochijin] + 3) * 60)
                goto reimu_joochijin_case0_retire; // TRANSITIONAL (docs/REIMU_OBJECT_ACTION_SWITCH_2026_11_23.md): shared retire block gives case 0 the target tail-merge host
            {
                const short owner_action =
                    owner_character
                        ->current_action; // TRANSITIONAL (docs/REIMU_OBJECT_ACTION_SWITCH_2026_11_23.md): keeps optimizer-local numbering for 869/901/908
                if ((owner_action == ReimuSkillJoochijin ||
                     owner_action == ReimuSkillJoochijin + SkillStrong) &&
                    owner_character->sequence_index == 0) {
                reimu_joochijin_case0_retire:
                    --active;
                    return;
                }
            }
            break;
        }
        case 1:
            scale_x += 0.5;
            scale_y += 0.5;
            if (color_red < 20) {
                if (color_alpha < 20) {
                    --active;
                    return;
                }
                color_alpha -= 20;
                color_green = color_red = 0;
                break;
            } else {
                color_fade = true;
            }
            break;
        case 2: {
            const float jitter =
                static_cast<float>(static_cast<unsigned int>(selector_random_roll(100))) * 0.01f;
            scale_x = jitter + 1.0;
            scale_y = scale_x;
            if (!parent_object) {
                --active;
                return;
            }
            position_x = parent_object->position_x;
            position_y = parent_object->position_y;
            if (parent_object->sequence_index != 0 && parent_object->sequence_index != 9) {
                --active;
                return;
            }
            break;
        }
        case 3: {
            if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 3)
                replace_secondary_animation(992, 4.0f, 60, 1, RenderBlendAdditive);
            spawn_params[SpawnParamHeading] += selector_random_roll(360) - 180u;
            spawn_params[SpawnParamSpeed] = selector_random_roll(60) + 40u;
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            set_secondary_animation_alpha(alpha_0);
            if (!(alpha_0 >= 5.0f)) {
                --active;
                return;
            }
            alpha_0 -= 5.0;
            position_x += facing * velocity_x;
            position_y += velocity_y;
            break;
        }
        case 4:
            if (!parent_object) {
                --active;
                return;
            }
            count_projectile_graze(0);
            if (attack_state.collision_result != 0) {
                ++phase_0;
                if (phase_0 >= 6) {
                    phase_0 = 0;
                    attack_state.collision_result = 0;
                }
            }
            if (attack_state.remaining_hits > 0 && parent_object->phase_0 != 1) {
                const float jitter =
                    static_cast<float>(static_cast<unsigned int>(selector_random_roll(10))) * 0.01f;
                scale_x = jitter + 1.0;
                scale_y = scale_x;
            } else {
                attack_state.remaining_hits = 0;
                scale_x *= 0.9f;
                scale_y += growth_0;
                growth_0 -= 0.1f;
                if (growth_0 < 0.0f)
                    growth_0 = 0.0f;
                if (color_alpha >= 10)
                    color_alpha -= 10;
                else
                    color_alpha = 0;
            }
            break;
        case 6:
        case 7: {
            const float jitter =
                static_cast<float>(static_cast<unsigned int>(selector_random_roll(10))) * 0.01f;
            scale_x = jitter + 1.0;
            scale_y = scale_x;
            if (sequence_time >= 40) {
                phase_0 = 1;
                if (sequence_time >= 55) {
                    if (color_alpha < 20) {
                        --active;
                        return;
                    }
                    color_alpha -= 20;
                    color_fade = true;
                }
            } else {
                if (sequence_time % 10 == 0) {
                    owner_character->play_character_sound(16);
                    float params[3] = {0.0f, 0.0f, 1.0f};
                    reinterpret_cast<ReimuObjectOwnerSpawnView *>(owner_character)
                        ->spawn_owned_object_via_manager(
                            ReimuObjectJoochijin, position_x, position_y,
                            static_cast<unsigned char>(facing), -1, params, 3);
                }
            }
            break;
        }
        case 8: {
            spawn_params[SpawnParamSpeed] *= 0.9f;
            rotation_z = spin_1 + rotation_z;
            spin_1 *= 0.98f;
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            const signed char decrement = fade_0;
            if (color_red >= decrement) {
                color_green -= decrement;
                color_red = color_red - static_cast<unsigned char>(fade_0);
            } else {
                if (color_alpha < decrement) {
                    --active;
                    return;
                }
                color_alpha -= decrement;
                color_green = color_red = 0;
            }
            position_x += facing * velocity_x;
            position_y += velocity_y;
            break;
        }
        case 9: {
            if (velocity_x > 0.0f) {
                velocity_x -= 0.5;
                if (velocity_x < 0.0f)
                    velocity_x = 0.0f;
            } else {
                const float dx = attack_state.opponent->position_x - position_x;
                if (fabs(dx) <= 120.0 &&
                    fabs(attack_state.opponent->position_y - position_y) <= 10.0) {
                    select_sequence(6);
                    float params[3] = {0.0f, 0.0f, 4.0f};
                    spawn_parented_related_object(ReimuObjectJoochijin, position_x, position_y,
                                                  facing, 1, params, 3);
                    int remaining = 14;
                    do {
                        params[SpawnParamHeading] =
                            static_cast<unsigned int>(selector_random_roll(360));
                        params[SpawnParamSpeed] = static_cast<float>(static_cast<unsigned int>(
                                                      selector_random_roll(25))) +
                                                  15.0;
                        params[SpawnParamVariant] = 8.0f;
                        spawn_parented_related_object(ReimuObjectJoochijin, position_x, position_y,
                                                      facing, 1, params, 3);
                    } while (--remaining != 0);
                    return;
                }
                const int remainder = sequence_time % 30;
                if (remainder == 0 || remainder == 2 || remainder == 4) {
                    float params[3];
                    params[SpawnParamHeading] =
                        45.0 -
                        static_cast<float>(static_cast<unsigned int>(selector_random_roll(270)));
                    params[SpawnParamSpeed] = static_cast<unsigned int>(selector_random_roll(40));
                    params[SpawnParamVariant] = 3.0f;
                    const double origin_y = position_y + 50.0;
                    const double origin_x = position_x + 100.0;
                    reinterpret_cast<ReimuObjectOwnerSpawnView *>(owner_character)
                        ->spawn_owned_object_via_manager(
                            ReimuObjectJoochijin,
                            origin_x - static_cast<float>(
                                           static_cast<unsigned int>(selector_random_roll(200))),
                            origin_y - static_cast<float>(
                                           static_cast<unsigned int>(selector_random_roll(100))),
                            static_cast<unsigned char>(facing), 1, params, 3);
                }
            }

            if (sequence_time >= (owner_character->skill_levels[ReimuLevelJoochijin] + 3) * 60) {
                --active;
                return;
            }
            if ((owner_character->current_action == ReimuSkillJoochijin ||
                 owner_character->current_action == ReimuSkillJoochijin + SkillStrong) &&
                owner_character->sequence_index == 0) {
                --active;
                return;
            }
            position_x += facing * velocity_x;
            break;
        }
        default:
            color_fade = false;
            break;
        }
        if (color_fade) {
            color_green -= 20;
            color_red -= 20;
        }
        if (advance_animation())
            --active;
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 1)
            --active;
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 2)
            --active;
        return;
    }

    case ReimuObjectFuumaAkuuketsu:
        if (attack_state.collision_result == th105::CollisionClashOverpowered ||
            (sequence_index == 0 && scatter_if_owner_hit(ScatterOnOwnerHit, 0, 3))) {
            --active;
            return;
        }
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 0) {
            replace_secondary_animation(993, 4.0f, 5, 1, RenderBlendAdditive);
            attack_state.remaining_hits = 1;
            work_short_0 = 0;
        }
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 1) {
            scale_x = 2.0f;
            scale_y = scale_x;
        }
        if (sequence_index == 0) {
            rotation_z = spawn_params[SpawnParamHeading];
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            count_projectile_graze(3);
            if (attack_state.remaining_hits <= 0 &&
                attack_state.collision_result != th105::CollisionHitConfirm) {
                float params[3] = {-rotation_z, 0.0f, 2.0f};
                spawn_unparented_related_object(ReimuObjectFuumaAkuuketsu, position_x, position_y,
                                                facing, 1, params, 3);
                release_secondary_animation_renderer();
                next_sequence_block();
                velocity_x = -velocity_x * 0.5;
                const float launch =
                    static_cast<float>(static_cast<unsigned int>(selector_random_roll(60))) * 0.1f;
                velocity_y = launch + 7.0;
                return;
            }
            if (position_y <= 0.0f) {
                float params[3] = {-rotation_z, 0.0f, 2.0f};
                spawn_unparented_related_object(ReimuObjectFuumaAkuuketsu, position_x, position_y,
                                                facing, 1, params, 3);
                release_secondary_animation_renderer();
                next_sequence_block();
                velocity_x *= 0.25;
                const float launch =
                    static_cast<float>(static_cast<unsigned int>(selector_random_roll(60))) * 0.1f;
                velocity_y = launch + 7.0;
                return;
            }
        }
        if (sequence_index <= 1) {
            position_x += facing * velocity_x;
            position_y += velocity_y;
        }
        if (sequence_index == 1) {
            velocity_y -= 0.25;
            rotation_z += 35.0;
            if (color_alpha >= 5) {
                color_alpha -= 5;
            } else {
                color_alpha = 0;
                --active;
                return;
            }
        }
        if (sequence_index == 2) {
            scale_x += 0.02f;
            scale_y += 0.02f;
            if (color_alpha >= 10) {
                color_alpha -= 10;
            } else {
                color_alpha = 0;
                --active;
                return;
            }
        }
        if (sequence_index == 3) {
            rotation_z -= 35.0;
            position_x = owner_character->position_x;
            position_y = owner_character->position_y + 100.0;
            // 821 has separate exits: two retire through the tail shared with 812 and
            // 822, the last is its own.
            if (owner_character->current_action != ReimuSkillJoochijin &&
                owner_character->current_action != ReimuSkillJoochijin + SkillStrong) {
                --active;
                return;
            }
            if (owner_character->sequence_index == 3 && owner_character->frame_index >= 4) {
                --active;
                return;
            }
            if (owner_character->sequence_index >= 4) {
                --active;
                return;
            }
        }
        if (sequence_index == 4) {
            position_x = owner_character->position_x;
            position_y = owner_character->position_y + 100.0;
            rotation_z += 10.0;
        }
        if (position_x > 1380.0 || position_x < -100.0 || position_y > 1000.0 ||
            position_y < -120.0) {
            --active;
            return;
        }
        if (advance_animation())
            --active;
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 2)
            --active;
        return;

    case ReimuObjectSetsunaAkuuketsu: {
        float setsuna_akuuketsu_health_params[4];
        float setsuna_akuuketsu_phase_params[4];
        if (attack_state.collision_result == th105::CollisionClashOverpowered) {
            --active;
            return;
        }
        switch (sequence_index) {
        case 0:
            if (owner_character->attack_state.health <= 0) {
                setsuna_akuuketsu_health_params[SpawnParamHeading] = 0.0f;
                setsuna_akuuketsu_health_params[SpawnParamSpeed] = 0.0f;
                setsuna_akuuketsu_health_params[SpawnParamVariant] = 2.0f;
                setsuna_akuuketsu_health_params[SpawnParamDuration3] = 0.0f;
                spawn_unparented_related_object(ReimuObjectSetsunaAkuuketsu, position_x, position_y,
                                                facing, 1, setsuna_akuuketsu_health_params, 4);
                setsuna_akuuketsu_health_params[SpawnParamVariant] = 3.0f;
                spawn_unparented_related_object(ReimuObjectSetsunaAkuuketsu, position_x, position_y,
                                                facing, 1, setsuna_akuuketsu_health_params, 4);
                --active;
                return;
            }
            if (frame_index == 0) {
                spawn_params[SpawnParamSpeed] *= 0.85f;
                if (spawn_params[SpawnParamSpeed] < 0.5f)
                    spawn_params[SpawnParamSpeed] = 0.5f;
                if (sequence_time >= 15)
                    attack_state.remaining_hits = 0;
                if (sequence_time >= spawn_params[SpawnParamDuration3]) {
                    owner_character->play_character_sound(19);
                    next_sequence_frame();
                    attack_state.remaining_hits = 1;
                    attack_state.collision_result = 0;
                    spawn_params[SpawnParamSpeed] = 5.0f;
                    turn_heading_toward_related(0.0f, 360.0f, 100.0f);
                    const float heading =
                        static_cast<float>(static_cast<unsigned int>(selector_random_roll(30))) -
                        15.0 + spawn_params[SpawnParamHeading];
                    spawn_params[SpawnParamHeading] = heading;
                    rotation_z = heading;
                    float params[4] = {heading, 0.0f, 1.0f, 0.0f};
                    spawn_parented_related_object(ReimuObjectSetsunaAkuuketsu, position_x,
                                                  position_y, facing, -1, params, 4);
                    return;
                }
                set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            }
            if (frame_index == 1) {
                if (frame_timer == 0)
                    replace_secondary_animation(992, 10.0f, 10, 1, RenderBlendAdditive);
                if (attack_state.collision_result != 0) {
                    setsuna_akuuketsu_phase_params[SpawnParamHeading] = 0.0f;
                    setsuna_akuuketsu_phase_params[SpawnParamSpeed] = 0.0f;
                    setsuna_akuuketsu_phase_params[SpawnParamVariant] = 2.0f;
                    setsuna_akuuketsu_phase_params[SpawnParamDuration3] = 0.0f;
                    spawn_unparented_related_object(ReimuObjectSetsunaAkuuketsu, position_x,
                                                    position_y, facing, 1,
                                                    setsuna_akuuketsu_phase_params, 4);
                    setsuna_akuuketsu_phase_params[SpawnParamVariant] = 3.0f;
                    spawn_unparented_related_object(ReimuObjectSetsunaAkuuketsu, position_x,
                                                    position_y, facing, 1,
                                                    setsuna_akuuketsu_phase_params, 4);
                    --active;
                    return;
                }
                turn_heading_toward_related(0.0f, 0.1f, 100.0f);
                rotation_z = spawn_params[SpawnParamHeading];
                spawn_params[SpawnParamSpeed] += 1.5;
                set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                if (position_x > 1380.0 || position_x < -100.0 || position_y < -400.0 ||
                    position_y > 1080.0) {
                    --active;
                    return;
                }
            }
            break;
        case 1:
            if (!parent_object) {
                --active;
                return;
            }
            position_x = parent_object->position_x;
            position_y = parent_object->position_y;
            rotation_z = parent_object->rotation_z;
            scale_x = lookup_orientation_sine_quantized_abs(sequence_time * 10.0) * 0.1f + 1.0;
            scale_y = scale_x;
            if (color_alpha <= 205)
                color_alpha += 50;
            else
                color_alpha = 255;
            break;
        case 2:
            scale_x -= 0.05f;
            scale_y = scale_x;
            if (color_alpha >= 20) {
                color_alpha -= 20;
                color_red -= 20;
                color_green -= 20;
            } else {
                --active;
                return;
            }
            break;
        case 3:
            scale_x += 0.2f;
            scale_y = scale_x;
            if (color_alpha >= 20) {
                color_alpha -= 20;
                color_red -= 20;
                color_green -= 20;
            } else {
                --active;
                return;
            }
            break;
        case 4:
            scale_x += 0.1f;
            scale_y = scale_x;
            rotation_z += spin_0;
            if (frame_timer == 0) {
                // The last spawn word is stored after the first RNG call.
                float params[4];
                params[SpawnParamHeading] = 0.0f;
                params[SpawnParamSpeed] = 0.0f;
                params[SpawnParamVariant] = selector_random_roll(100) < 50u ? 5.0f : 6.0f;
                params[SpawnParamDuration3] = 0.0f;
                const double origin_y = position_y + 100.0;
                const double origin_x = position_x + 100.0;
                // The arguments are prepared as metadata, direction, Y, X.
                spawn_unparented_related_object(
                    ReimuObjectSetsunaAkuuketsu,
                    origin_x -
                        static_cast<float>(static_cast<unsigned int>(selector_random_roll(200))),
                    origin_y -
                        static_cast<float>(static_cast<unsigned int>(selector_random_roll(200))),
                    1 - 2 * (selector_random_roll(100) > 50u), 1, params, 4);
            }
            if (spin_0 > 0.0f) {
                spin_0 -= 0.1f;
                if (spin_0 < 0.1f)
                    spin_0 = 0.1f;
            }
            if (spin_0 < 0.0f) {
                spin_0 += 0.1f;
                if (spin_0 > (-0.1f))
                    spin_0 = -0.1f;
            }
            if (color_red < 15) {
                --active;
                return;
            }
            color_red -= 15;
            color_green -= 15;
            color_alpha -= 15;
            velocity_y += 0.1f;
            break;
        case 5:
        case 6:
            scale_x *= 0.99f;
            scale_y += 0.005f;
            if (color_alpha < 4) {
                --active;
                return;
            }
            color_red -= 4;
            color_green -= 4;
            color_alpha -= 4;
            velocity_y -= 0.1f;
            if (velocity_x < 1.0f)
                velocity_y = 1.0f;
            break;
        }
        position_x += facing * velocity_x;
        position_y += velocity_y;
        if (advance_animation())
            --active;
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 2)
            --active;
        return;
    }

    case ReimuObjectShoutenkyaku: {
        if (sequence_index == 0) {
            if (owner_character->current_action != ReimuSkillShoutenkyaku &&
                owner_character->current_action != ReimuSkillShoutenkyaku + SkillStrong &&
                owner_character->current_action != ReimuSkillShouchiShoutenkyaku &&
                owner_character->current_action != ReimuSkillShouchiShoutenkyaku + SkillStrong &&
                owner_character->current_action != ReimuSpellTenhaFuujinkyaku) {
                --active;
                return;
            }
            position_x = owner_character->position_x;
            position_y = owner_character->position_y;
        }
        if (sequence_index == 1 && owner_character->current_action != ReimuSpellTenhaFuujinkyaku &&
            owner_character->current_action != ReimuSkillShouchiShoutenkyaku &&
            owner_character->current_action != ReimuSkillShouchiShoutenkyaku + SkillStrong) {
            --active;
            return;
        }
        if (owner_character->current_action != ReimuSkillShoutenkyaku &&
            owner_character->current_action != ReimuSkillShoutenkyaku + SkillStrong &&
            owner_character->current_action != ReimuSkillShouchiShoutenkyaku &&
            owner_character->current_action != ReimuSkillShouchiShoutenkyaku + SkillStrong &&
            owner_character->current_action != ReimuSpellTenhaFuujinkyaku)
            return;
        if (owner_character->attack_state.hit_stop != 0)
            return;
        if (sequence_index == 1) {
            rotation_z = spawn_params[SpawnParamHeading];
            set_velocity_polar(spawn_params[SpawnParamHeading], 35.0f);
            scale_x += 0.1f;
            scale_y *= 0.85f;
        }
        {
            if (advance_animation())
                --active;
            if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 1)
                --active;
            return;
        }
    }

    case ReimuObjectMelee:
        switch (sequence_index) {
        case 1:
            scale_x += 0.025f;
            scale_y = scale_x;
            if (owner_character->current_action !=
                FighterAttack6A) // TRANSITIONAL (docs/REIMU_OBJECT_ACTION_SWITCH_2026_11_23.md): separate test gives 848 the target tail-merge host
            {
                --active;
                return;
            }
            if (owner_character->frame_index == 0) {
                --active;
                return;
            }
            break;
        case 3:
            rotation_z += 6.0;
            if (flag_0 == 0) {
                position_relative_to_owner_offsets(150, 65);
                if (sequence_time % 3 == 0) {
                    float params[3] = {rotation_z, 0.0f, 4.0f};
                    spawn_unparented_related_object(ReimuObjectMelee, position_x, position_y,
                                                    facing, 1, params, 3);
                }
                if (owner_character->current_action != FighterAirAttackA) {
                    flag_0 = 1;
                    return;
                }
                if (owner_character->sequence_index == 0 && owner_character->frame_index == 0) {
                    flag_0 = 1;
                    return;
                }
                if (owner_character->sequence_index == 2) {
                    flag_0 = 1;
                    return;
                }
            } else {
                if (color_alpha >= 20) {
                    color_alpha -= 20;
                } else {
                    --active;
                    return;
                }
            }
            break;
        case 4:
            rotation_z -= 5.0;
            scale_x += 0.05f;
            scale_y = scale_x;
            if (color_alpha >= 20) {
                color_alpha -= 20;
            } else {
                --active;
                return;
            }
            break;
        case 5:
            if (owner_character->current_action != FighterAirAttack2A) {
                --active;
                return;
            }
            position_relative_to_owner_offsets(0, 0);
            break;
        }
        if (owner_character->attack_state.hit_stop != 0)
            return;
        if (advance_animation()) {
            --active;
            return;
        }
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 2) {
            --active;
            return;
        }
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 6) {
            --active;
            return;
        }
        return;

    case ReimuObjectMusouMyouju:
        if (attack_state.collision_result == th105::CollisionClashOverpowered) {
            --active;
            return;
        }
        if (attack_state.collision_result == th105::CollisionGrazed) {
            attack_state.collision_result = 0;
            attack_state.remaining_hits = 1;
        }
        if (attack_state.collision_result != 0 && frame_index < 2) {
            shake_camera(2.0f);
            frame_timer = 0;
            frame_index = 2;
            rotation_x = 0.0f;
            rotation_y = 0.0f;
            rotation_z = 0.0f;
            scale_x = 4.0f;
            scale_y = 4.0f;
            float params[3] = {0.0f, 0.0f, sequence_index};
            spawn_unparented_related_object(ReimuObjectMusouFuuinB, position_x, position_y, facing,
                                            1, params, 3);
            for (int remaining = 4; remaining != 0; --remaining) {
                params[SpawnParamHeading] = mt19937_next_u32() % 360u;
                spawn_unparented_related_object(ReimuObjectMusouMyoujuChild, position_x, position_y,
                                                facing, 1, params, 3);
            }
            return;
        }
        if (frame_index == 0) {
            turn_heading_toward_related(0.0f, turn_0 + 1.0, 100.0f);
            turn_0 += 0.05f;
            if (turn_0 >= 2.5f)
                turn_0 = 2.5f;
            pace_1 += 15;
            scale_x += 0.1f;
            scale_y += 0.1f;
            if (scale_x > 1.0f) {
                scale_x = 1.0f;
                scale_y = 1.0f;
                replace_secondary_animation(993 - sequence_index, 40.0f, 15, 1,
                                            RenderBlendAdditive);
            }
            set_velocity_polar(spawn_params[SpawnParamHeading], pace_1 * 0.01f);
        }
        if (frame_index == 1) {
            pace_1 += 75;
            turn_heading_toward_related(0.0f, 2.0f, 100.0f);
            set_velocity_polar(spawn_params[SpawnParamHeading], pace_1 * 0.01f);
        }
        if (frame_index == 2) {
            velocity_x = 0.0f;
            velocity_y = 0.0f;
            pace_1 = 0;
            scale_x -= 0.2f;
            scale_y -= 0.2f;
            color_alpha -= 10;
            if (scale_x < 0.0f) {
                --active;
                return;
            }
        }
        set_velocity_polar(spawn_params[SpawnParamHeading], pace_1 * 0.01f);
        position_x += facing * velocity_x;
        position_y += velocity_y;
        rotation_z += 10.0;
        if (position_x > 1480.0 || position_x < -200.0 || position_y > 1580.0 ||
            position_y < -640.0) {
            --active;
            return;
        }
        {
            if (advance_animation())
                --active;
            return;
        }

    case ReimuObjectUnlistedSpell204:
        if (owner_character->current_action == FighterSpellActionFirst + 4) {
            position_x = owner_character->position_x;
            position_y = owner_character->position_y;
        }
        if (attack_state.collision_result != 0) {
            ++count_0;
            if (count_0 > 2) {
                count_0 = 0;
                attack_state.collision_result = 0;
            }
        }
        if (sequence_index == 1) {
            if (sequence_time == 60) {
                float variant = 2.0f;
                reinterpret_cast<ReimuObjectOwnerSpawnView *>(owner_character)
                    ->spawn_owned_object_via_manager(ReimuObjectUnlistedSpell204, position_x,
                                                     position_y, static_cast<unsigned char>(facing),
                                                     1, &variant, 1);
            }
            if (sequence_time > 60) {
                attack_state.remaining_hits = 0;
                degrees_2 += 4;
                if (degrees_2 > 90) {
                    --active;
                    return;
                }
                scale_x *= 0.75;
            }
        }
        if (sequence_index == 2) {
            scale_x =
                lookup_orientation_cosine_quantized_abs(sequence_time * 3.0) * 0.05f + scale_x;
            scale_y =
                lookup_orientation_cosine_quantized_abs(sequence_time * 3.0) * 0.05f + scale_y;
            if (color_alpha > 10) {
                color_alpha -= 10;
            } else {
                --active;
                return;
            }
        }
        {
            if (advance_animation())
                --active;
            return;
        }

    case ReimuObjectOnmyouHougyoku:
        if (owner_character->current_action == ReimuSpellOnmyouHougyoku) {
            position_x = facing * 228 + owner_character->position_x;
            position_y = owner_character->position_y + 93.0;
        }
        if (sequence_index < 2) {
            if ((owner_character->current_action == ReimuSpellOnmyouHougyoku &&
                 owner_character->sequence_index > 1) ||
                owner_character->current_action != ReimuSpellOnmyouHougyoku ||
                attack_state.remaining_hits == 0) {
                owner_character->flag_4 = 1;
                scale_x = 3.0f;
                scale_y = 3.0f;
                select_sequence(2);
                return;
            }
            if (sequence_time % 10 == 0) {
                float params[3] = {0.0f, 0.0f, 3.0f};
                spawn_unparented_related_object(ReimuObjectOnmyouHougyoku, position_x, position_y,
                                                facing, 1, params, 3);
            }
        }
        rotation_z -= 2.0;
        if (attack_state.collision_result == th105::CollisionGrazed) {
            ++attack_state.remaining_hits;
            attack_state.collision_result = 0;
        }
        if (attack_state.collision_result != 0) {
            ++count_0;
            if (count_0 > 5) {
                count_0 = 0;
                attack_state.collision_result = 0;
            }
        }
        if (sequence_index == 2) {
            scale_x *= 0.8f;
            scale_y *= 0.8f;
            if (color_alpha < 15) {
                --active;
                return;
            }
            color_alpha -= 15;
        }
        if (sequence_index == 3) {
            scale_x += 0.1f;
            scale_y += 0.1f;
            if (color_alpha >= 20) {
                color_alpha -= 20;
            } else {
                --active;
                return;
            }
        }
        if (advance_animation())
            --active;
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 3) {
            --active;
            return;
        }
        return;

    case ReimuObjectMusouFuuinA:
        if (attack_state.collision_result == th105::CollisionClashOverpowered) {
            --active;
            return;
        }
        count_projectile_graze(0);
        if (frame_timer == 0 && frame_index == 1) {
            attack_state.collision_result = 0;
            replace_secondary_animation(993 - sequence_index, 40.0f, 15, 1, RenderBlendAdditive);
        }
        if (attack_state.collision_result != 0 && frame_index < 2) {
            shake_camera(2.0f);
            frame_timer = 0;
            frame_index = 2;
            rotation_x = 0.0f;
            rotation_y = 0.0f;
            rotation_z = 0.0f;
            scale_x = 4.0f;
            scale_y = 4.0f;
            float params[3] = {0.0f, 0.0f, sequence_index};
            spawn_unparented_related_object(ReimuObjectMusouFuuinB, position_x, position_y, facing,
                                            1, params, 3);
            for (int remaining = 4; remaining != 0; --remaining) {
                params[SpawnParamHeading] = mt19937_next_u32() % 360u;
                spawn_unparented_related_object(ReimuObjectMusouMyoujuChild, position_x, position_y,
                                                facing, 1, params, 3);
            }
            return;
        }
        if (frame_index == 0) {
            turn_heading_toward_related(0.0f, 2.0f, 100.0f);
            pace_1 -= 50;
            if (pace_1 < 0) {
                pace_1 = 0;
                frame_index = 1;
                frame_timer = 0;
                scale_x = 1.5f;
                scale_y = 1.5f;
                return;
            }
            scale_x += 0.1f;
            scale_y += 0.1f;
            if (scale_x > 1.5f) {
                scale_x = 1.5f;
                scale_y = 1.5f;
            }
            set_velocity_polar(spawn_params[SpawnParamHeading], pace_1 * 0.01f);
        }
        if (frame_index == 1) {
            turn_heading_toward_related(0.0f, 4.5f, 100.0f);
            pace_1 += 75;
            set_velocity_polar(spawn_params[SpawnParamHeading], pace_1 * 0.01f);
        }
        if (frame_index == 2) {
            velocity_x = 0.0f;
            velocity_y = 0.0f;
            pace_1 = 0;
            scale_x -= 0.2f;
            scale_y -= 0.2f;
            color_alpha -= 10;
            if (scale_x < 0.0f) {
                --active;
                return;
            }
        }
        set_velocity_polar(spawn_params[SpawnParamHeading], pace_1 * 0.01f);
        position_x += facing * velocity_x;
        position_y += velocity_y;
        rotation_z += 10.0;
        if (position_x > 1680.0 || position_x < -400.0 || position_y > 1480.0 ||
            position_y < -520.0) {
            --active;
            return;
        }
        {
            if (advance_animation())
                --active;
            return;
        }

    case ReimuObjectUnlistedSpell202:
        if (attack_state.collision_result == th105::CollisionClashOverpowered) {
            --active;
            return;
        }
        if (attack_state.collision_result == th105::CollisionGrazed) {
            attack_state.collision_result = 0;
            attack_state.remaining_hits = 1;
        }
        if (attack_state.collision_result != 0 && frame_index < 2) {
            shake_camera(2.0f);
            frame_timer = 0;
            frame_index = 2;
            rotation_x = 0.0f;
            rotation_y = 0.0f;
            rotation_z = 0.0f;
            scale_x = 4.0f;
            scale_y = 4.0f;
            return;
        }
        if (frame_index == 0) {
            scale_x += 0.1f;
            scale_y += 0.1f;
            if (scale_x > 1.0f) {
                scale_x = 1.0f;
                scale_y = 1.0f;
                frame_timer = 0;
                frame_index = 1;
                replace_secondary_animation(993 - sequence_index, 40.0f, 15, 1,
                                            RenderBlendAdditive);
            }
        }
        if (frame_index < 2) {
            turn_heading_toward_related(0.0f, 0.25f, 50.0f);
            pace_1 += 50;
            set_velocity_polar(spawn_params[SpawnParamHeading], pace_1 * 0.01f + 10.0);
        }
        if (frame_index == 2) {
            velocity_x = 0.0f;
            velocity_y = 0.0f;
            pace_1 = 0;
            scale_x -= 0.2f;
            scale_y -= 0.2f;
            color_alpha -= 10;
            if (scale_x < 0.0f) {
                --active;
                return;
            }
        }
        set_velocity_polar(spawn_params[SpawnParamHeading], pace_1 * 0.01f);
        position_x += facing * velocity_x;
        position_y += velocity_y;
        rotation_z += 10.0;
        if (position_x > 1480.0 || position_x < -200.0 || position_y > 1280.0 ||
            position_y < -320.0) {
            --active;
            return;
        }
        {
            if (advance_animation())
                --active;
            return;
        }

    case ReimuObjectUnlistedSpell205:
        if (attack_state.collision_result == th105::CollisionClashOverpowered) {
            --active;
            return;
        }
        if (attack_state.collision_result == th105::CollisionGrazed)
            attack_state.collision_result = 0;
        degrees_3 += 5;
        if (degrees_3 > 90)
            degrees_3 = 90;
        scale_y = lookup_orientation_sine_quantized_abs(degrees_3);
        scale_x = 4.0 - lookup_orientation_sine_quantized_abs(degrees_3) * 3.0;
        if (state_0 == 0) {
            velocity_x = 1.5f;
            velocity_y = 0.0f;
            if (sequence_time > 10) {
                scale_x = 1.0f;
                scale_y = scale_x;
                count_2 = 0;
                count_1 = 0;
                state_0 = 1;
            }
        }
        if (state_0 == 1) {
            attack_state.remaining_hits = 1;
            if (attack_state.collision_result == th105::CollisionGrazed)
                attack_state.collision_result = 0;
            if (attack_state.collision_result != 0) {
                ++count_2;
                if (count_2 > 10) {
                    count_2 = 0;
                    attack_state.collision_result = 0;
                }
            }
            ++count_1;
            if (count_1 > 300)
                state_0 = 2;
        }
        if (state_0 == 2) {
            attack_state.remaining_hits = 0;
            if (color_alpha < 8) {
                --active;
                return;
            }
            color_alpha -= 8;
            color_red -= 8;
            color_green -= 8;
        }
        position_x += facing * velocity_x;
        position_y += velocity_y;
        if (position_x > 1480.0 || position_x < -200.0 || position_y > 1280.0 ||
            position_y < -320.0) {
            --active;
            return;
        }
        {
            if (advance_animation())
                --active;
            return;
        }

    case ReimuObjectHappouKibakujin:
        if (owner_character->current_action == ReimuSpellHappouKibakujin) {
            position_x = owner_character->position_x;
            position_y = owner_character->position_y;
        }
        if (attack_state.collision_result != 0) {
            ++count_0;
            if (count_0 > 2) {
                count_0 = 0;
                attack_state.collision_result = 0;
            }
        }
        if (sequence_index == 1) {
            if (sequence_time == 120 ||
                (owner_character->current_action != ReimuSpellHappouKibakujin &&
                 sequence_time <= 119)) {
                sequence_time = 121;
                float variant = 2.0f;
                reinterpret_cast<ReimuObjectOwnerSpawnView *>(owner_character)
                    ->spawn_owned_object_via_manager(ReimuObjectHappouKibakujin, position_x,
                                                     position_y, static_cast<unsigned char>(facing),
                                                     1, &variant, 1);
            }
            if (sequence_time > 120) {
                attack_state.remaining_hits = 0;
                degrees_2 += 4;
                if (degrees_2 > 90) {
                    --active;
                    return;
                }
                scale_x *= 0.75;
            }
        }
        if (sequence_index == 2) {
            scale_x =
                lookup_orientation_cosine_quantized_abs(sequence_time * 3.0) * 0.05f + scale_x;
            scale_y =
                lookup_orientation_cosine_quantized_abs(sequence_time * 3.0) * 0.05f + scale_y;
            if (color_alpha > 10) {
                color_alpha -= 10;
            } else {
                --active;
                return;
            }
        }
        {
            if (advance_animation())
                --active;
            return;
        }

    case ReimuObjectMeijuAntou:
        if (attack_state.collision_result == th105::CollisionClashOverpowered) {
            --active;
            return;
        }
        if (attack_state.collision_result == th105::CollisionGrazed) {
            attack_state.collision_result = 0;
            ++attack_state.remaining_hits;
        }
        if (attack_state.collision_result == th105::CollisionClashInterrupted &&
            attack_state.remaining_hits > 0)
            attack_state.collision_result = 0;
        if (sequence_index == 0) {
            if (sequence_time == 0 && frame_timer == 0 && frame_index == 0)
                set_velocity_polar(spawn_params[SpawnParamHeading], 15.0f);
            velocity_y -= 0.5;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                ++count_0;
                release_secondary_animation_renderer();
                velocity_y = -velocity_y;
                if (velocity_y > 17.5f)
                    velocity_y = 17.5f;
                attack_state.collision_result = 0;
                if (count_0 >= 2 && frame_index == 0) {
                    set_sequence_frame(1);
                    attack_state.remaining_hits = 0;
                    sequence_time = 0;
                    return;
                }
                replace_secondary_animation(992, 60.0f, 20, 1, RenderBlendAdditive);
            }
            if ((position_x > 1260.0f && facing == 1) || (position_x < 20.0f && facing == -1)) {
                facing = -facing;
                attack_state.collision_result = 0;
            }
            if (frame_index == 0 && attack_state.remaining_hits == 0) {
                next_sequence_frame();
                sequence_time = 0;
                release_secondary_animation_renderer();
            }
            if (frame_index == 1 && sequence_time >= 30) {
                scale_x -= 0.1f;
                scale_y -= 0.1f;
                color_alpha -= 10;
                if (scale_x < 0.0f) {
                    --active;
                    return;
                }
            }
            position_x += facing * velocity_x;
            position_y += velocity_y;
            rotation_z += 10.0;
        }
        if (sequence_index == 1) {
            if (color_alpha < 12) {
                --active;
                return;
            }
            color_alpha -= 12;
            color_red -= 12;
            color_green -= 12;
        }
        if (sequence_index == 2) {
            scale_x += 0.25;
            scale_y += 0.25;
            if (color_alpha >= 20) {
                color_alpha -= 20;
            } else {
                --active;
                return;
            }
            color_red -= 20;
            color_green -= 20;
        }
        if (position_x > 1480.0 || position_x < -200.0 || position_y > 1280.0 ||
            position_y < -320.0) {
            --active;
            return;
        }
        if (advance_animation())
            --active;
        if (sequence_index == 0 && frame_timer == 0 && frame_index == 1)
            release_secondary_animation_renderer();
        return;

    case ReimuObjectOnmyouKishinGyoku:
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 0) {
            attack_state.remaining_hits = 99;
            count_0 = 0;
        }
        if (sequence_index == 0) {
            velocity_x = 0.0f;
            velocity_y = 0.0f;
        }
        if (sequence_index == 1)
            velocity_x += 0.05f;
        if (attack_state.collision_result == th105::CollisionGrazed) {
            ++attack_state.remaining_hits;
            attack_state.collision_result = 0;
        }
        if (attack_state.collision_result != 0) {
            ++count_0;
            if (count_0 > 5) {
                count_0 = 0;
                attack_state.collision_result = 0;
            }
        }
        rotation_z -= 1.0;
        position_x = facing * velocity_x + position_x;
        position_y += velocity_y;
        if (position_x > 1680.0 || position_x < -400.0) {
            --active;
            return;
        }
        {
            if (advance_animation())
                --active;
            return;
        }

    case ReimuObjectMusouFuuinB: {
        const double pulse = lookup_orientation_sine_quantized_abs(sequence_time * 6);
        scale_x = pulse * 2.0 + 1.0;
        scale_y = scale_x;
        if (color_alpha < 25) {
            --active;
            return;
        }
        color_alpha -= 25;
        {
            if (advance_animation())
                --active;
            if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 1)
                --active;
            if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 2)
                --active;
            return;
        }
    }
    case ReimuObjectMusouMyoujuChild: {
        const float *const params = spawn_params;
        rotation_z = params[SpawnParamHeading];
        set_velocity_polar(params[SpawnParamHeading], params[SpawnParamSpeed]);
        scale_x += 0.1f;
        scale_y *= 0.8f;
        if (color_alpha < 10) {
            --active;
            return;
        }
        color_alpha -= 10;
        position_x = facing * velocity_x + position_x;
        position_y += velocity_y;
        {
            if (advance_animation())
                --active;
            if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 1)
                --active;
            if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 2)
                --active;
            return;
        }
    }
    case ReimuObjectUnlistedSpell216:
        if (attack_state.collision_result != 0) {
            ++count_1;
            if (count_1 > 15) {
                count_1 = 0;
                attack_state.collision_result = 0;
            }
        }
        if (sequence_index <= 1) {
            switch (flag_0) {
            case 0: {
                const Reimu *const owner = owner_character;
                if (owner->current_action == FighterSpellActionFirst + 16) {
                    if (owner->sequence_index <= 2) {
                        position_x = owner->position_x;
                    } else if (owner->sequence_index >= 3 && owner->sequence_index <= 5) {
                        if (owner->sequence_index == 3 && owner->frame_index == 1 &&
                            owner->frame_timer == 0) {
                            scale_x = 1.05f;
                            scale_y = 0.95f;
                        }
                        if (scale_x > 1.0f)
                            scale_x -= 0.005f;
                        if (scale_y < 1.0f)
                            scale_y += 0.005f;
                        if (owner->sequence_index == 5) {
                            if (count_2 % 30 == 0) {
                                float params[3];
                                params[SpawnParamVariant] = 2.0f;
                                for (float beam = 0.0f; beam < 8.0f; beam += 1.0f) {
                                    params[SpawnParamHeading] = beam * 45.0;
                                    params[SpawnParamSpeed] = 30.0f;
                                    spawn_unparented_related_object(
                                        ReimuObjectUnlistedSpell216, position_x,
                                        stage_surface_height_at_x(this), facing, 1, params, 3);
                                }
                            }
                            attack_state.remaining_hits = 99;
                            rotation_z += 2.0;
                        }
                        position_x = owner_character->position_x;
                        position_y = owner_character->position_y - 150.0;
                        ++count_2;
                    } else {
                        flag_0 = 1;
                        attack_state.remaining_hits = 0;
                    }
                } else {
                    flag_0 = 1;
                    attack_state.remaining_hits = 0;
                }
                break;
            }
            case 1:
                if (color_alpha < 10) {
                    --active;
                    return;
                }
                color_alpha -= 10;
                color_red -= 10;
                color_green -= 10;
                break;
            }
        }
        if (sequence_index == 2) {
            scale_x += 0.01f;
            scale_y = scale_x;
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            spawn_params[SpawnParamSpeed] -= 1.5;
            if (spawn_params[SpawnParamSpeed] < 0.5f)
                spawn_params[SpawnParamSpeed] = 0.5f;
            position_x += facing * velocity_x;
            position_y = velocity_y * 0.2f + position_y;
            if (color_alpha < 5) {
                --active;
                return;
            }
            color_alpha -= 5;
        }
        {
            if (advance_animation())
                --active;
            return;
        }

    case Reimu::SEVEN_ORB_OBJECT: {
        float seven_orb_sequence_params[3];
        float seven_orb_owner_params[3];
        if (attack_state.collision_result == th105::CollisionClashOverpowered) {
            --active;
            return;
        }
        switch (sequence_index) {
        case 0:
            if (owner_character->current_action == Reimu::RELEASE_SEVEN_ORB_SPELL) {
                spin_3 -= 0.5;
                if (spin_3 <= -15.0)
                    spin_3 = -15.0f;
                spawn_params[SpawnParamHeading] += spin_3;
                aspect_0 += 0.05f;
                if (aspect_0 >= 1.0f)
                    aspect_0 = 1.0f;
                rotation_z =
                    lookup_orientation_sine_quantized_abs(sequence_time * 4.0) * amplitude_1;
                position_x =
                    lookup_orientation_cosine_quantized_abs(-spawn_params[SpawnParamHeading]) *
                        spawn_params[SpawnParamRadius1] +
                    owner_character->position_x;
                position_y =
                    lookup_orientation_sine_quantized_abs(-spawn_params[SpawnParamHeading]) *
                        spawn_params[SpawnParamRadius1] * aspect_0 +
                    (owner_character->position_y + 100.0);
                if (owner_character->sequence_index >= 2) {
                    seven_orb_sequence_params[SpawnParamHeading] = 0.0f;
                    seven_orb_sequence_params[SpawnParamSpeed] = 0.0f;
                    seven_orb_sequence_params[SpawnParamVariant] = 2.0f;
                    spawn_unparented_related_object(Reimu::SEVEN_ORB_OBJECT, position_x, position_y,
                                                    facing, 1, seven_orb_sequence_params, 3);
                    --active;
                    return;
                }
            } else {
                spin_3 = lookup_orientation_sine_quantized_abs(sequence_time) * 10.0;
                spawn_params[SpawnParamHeading] += spin_3;
                rotation_z =
                    lookup_orientation_sine_quantized_abs(sequence_time * 4.0) * amplitude_1;
                position_x =
                    lookup_orientation_cosine_quantized_abs(-spawn_params[SpawnParamHeading]) *
                        spawn_params[SpawnParamRadius1] +
                    owner_character->position_x;
                position_y =
                    lookup_orientation_sine_quantized_abs(-spawn_params[SpawnParamHeading]) *
                        spawn_params[SpawnParamRadius1] * aspect_0 +
                    (owner_character->position_y + 100.0);
                if (lookup_orientation_sine_quantized_abs(spawn_params[SpawnParamHeading]) < 0.0)
                    draw_layer = -1;
                else
                    draw_layer = 1;
                spawn_params[SpawnParamRadius1] += speed_2;
                speed_2 -= 0.4f;
                if (speed_2 < 0.0f)
                    speed_2 = 0.0f;
            }
            if (flag_0 == 0 && owner_character->orb_charges > spawn_params[SpawnParamOrdinal3]) {
                flag_0 = 1;
                float params[3] = {0.0f, 0.0f, 1.0f};
                spawn_parented_related_object(Reimu::SEVEN_ORB_OBJECT, position_x, position_y,
                                              facing, 1, params, 3);
                params[SpawnParamVariant] = 2.0f;
                spawn_unparented_related_object(Reimu::SEVEN_ORB_OBJECT, position_x, position_y,
                                                facing, 1, params, 3);
                owner_character->play_character_sound(23);
            }
            if (owner_character->orb_charge_ticks <= 0 &&
                owner_character->current_action != Reimu::RELEASE_SEVEN_ORB_SPELL) {
                seven_orb_owner_params[SpawnParamHeading] = 0.0f;
                seven_orb_owner_params[SpawnParamSpeed] = 0.0f;
                seven_orb_owner_params[SpawnParamVariant] = 2.0f;
                spawn_unparented_related_object(Reimu::SEVEN_ORB_OBJECT, position_x, position_y,
                                                facing, 1, seven_orb_owner_params, 3);
                --active;
                return;
            }
            break;
        case 1:
            if (!parent_object) {
                --active;
                return;
            }
            position_x = parent_object->position_x;
            position_y = parent_object->position_y;
            color_alpha =
                lookup_orientation_sine_quantized_abs(parent_object->sequence_time * 3.0) * 127.0 +
                127.0;
            color_red =
                lookup_orientation_sine_quantized_abs(parent_object->sequence_time * 3.0) * 127.0 +
                127.0;
            color_green =
                lookup_orientation_sine_quantized_abs(parent_object->sequence_time * 3.0) * 127.0 +
                127.0;
            break;
        case 2:
            scale_x += 0.15f;
            scale_y = scale_x;
            if (color_alpha < 15) {
                --active;
                return;
            }
            color_alpha -= 15;
            color_green -= 15;
            color_red -= 15;
            break;
        case 3:
            count_projectile_graze(0);
            position_x += facing * velocity_x;
            position_y += velocity_y;
            if (position_x > 1380.0 || position_x < -100.0 || position_y > 1000.0 ||
                position_y < -200.0) {
                --active;
                return;
            }
            break;
        case 4:
            scale_x += 0.5;
            scale_y = scale_x;
            if (color_alpha >= 10) {
                color_alpha -= 10;
            } else {
                --active;
                return;
            }
            break;
        case 5:
            rotation_z += spin_0;
            spin_0 *= 0.95f;
            scale_x += 0.15f;
            scale_y *= 0.97f;
            if (sequence_time < 15 || color_alpha < 15) {
                --active;
                return;
            }
            color_alpha -= 15;
            break;
        }
        {
            if (advance_animation())
                --active;
            return;
        }
    }

    case ReimuStoryObjectYakuyokeKigan: {
        float owner_defeated_params[3];
        float expiry_params[4];
        float second_owner_defeated_params[3];
        switch (sequence_index) {
        case 0:
            if (owner_character->attack_state.health <= 0) {
                owner_defeated_params[SpawnParamHeading] = 0.0f;
                owner_defeated_params[SpawnParamSpeed] = 0.0f;
                owner_defeated_params[SpawnParamVariant] = 2.0f;
                spawn_unparented_related_object(ReimuStoryObjectYakuyokeKigan, position_x,
                                                position_y, facing, 1, owner_defeated_params, 3);
                --active;
                return;
            }
            count_projectile_graze(0);
            count_recoverable_clash(0);
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            if (sequence_time >= 40) {
                expiry_params[SpawnParamHeading] = spawn_params[SpawnParamHeading];
                expiry_params[SpawnParamSpeed] = 0.0f;
                expiry_params[SpawnParamVariant] = 3.0f;
                const int difficulty = g_battle_difficulty;
                if (difficulty == DifficultyLunatic)
                    expiry_params[SpawnParamLimit3] = 50.0f;
                else if (difficulty == DifficultyHard)
                    expiry_params[SpawnParamLimit3] = 25.0f;
                else if (difficulty == DifficultyNormal)
                    expiry_params[SpawnParamLimit3] = 15.0f;
                else if (difficulty == DifficultyEasy)
                    expiry_params[SpawnParamLimit3] = 8.0f;
                spawn_unparented_related_object(ReimuStoryObjectYakuyokeKigan, position_x,
                                                position_y, facing, 1, expiry_params, 4);
                --active;
                return;
            }
            break;
        case 1:
            if (attack_state.collision_result != 0 || owner_character->attack_state.health <= 0) {
                second_owner_defeated_params[SpawnParamHeading] = 0.0f;
                second_owner_defeated_params[SpawnParamSpeed] = 0.0f;
                second_owner_defeated_params[SpawnParamVariant] = 2.0f;
                spawn_unparented_related_object(ReimuStoryObjectYakuyokeKigan, position_x,
                                                position_y, facing, 1, second_owner_defeated_params,
                                                3);
                --active;
                return;
            }
            spawn_params[SpawnParamSpeed] += 0.4f;
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            if (position_x > 1380.0 || position_x < -100.0 || position_y < -200.0 ||
                position_y > 900.0) {
                --active;
                return;
            }
            break;
        case 2:
            scale_x *= 0.9f;
            scale_y = scale_x;
            if (sequence_time >= 5) {
                if (color_alpha < 10) {
                    --active;
                    return;
                }
                color_alpha -= 10;
                color_green -= 10;
                color_blue -= 10;
            }
            break;
        case 3:
            if (owner_character->attack_state.health <= 0) {
                --active;
                return;
            }
            if (sequence_time % 6 == 0) {
                float params[3] = {spawn_params[SpawnParamHeading], 0.0f, 1.0f};
                const float radius = counter_0 * 40.0;
                if (counter_0 == 0.0f) {
                    spawn_unparented_related_object(ReimuStoryObjectYakuyokeKigan, position_x,
                                                    position_y, facing, 1, params, 3);
                } else {
                    spawn_unparented_related_object(
                        ReimuStoryObjectYakuyokeKigan,
                        lookup_orientation_cosine_quantized_abs(90.0 - params[SpawnParamHeading]) *
                                radius * facing +
                            position_x,
                        lookup_orientation_sine_quantized_abs(90.0 - params[SpawnParamHeading]) *
                                radius +
                            position_y,
                        facing, 1, params, 3);
                    spawn_unparented_related_object(
                        ReimuStoryObjectYakuyokeKigan,
                        lookup_orientation_cosine_quantized_abs(-params[SpawnParamHeading] - 90.0) *
                                radius * facing +
                            position_x,
                        lookup_orientation_sine_quantized_abs(-params[SpawnParamHeading] - 90.0) *
                                radius +
                            position_y,
                        facing, 1, params, 3);
                }
                counter_0 += 1.0;
                owner_character->play_character_sound(0);
            }
            if (counter_0 >= spawn_params[SpawnParamLimit3]) {
                --active;
                return;
            }
            break;
        }
        position_x += facing * velocity_x;
        position_y += velocity_y;
        {
            if (advance_animation())
                --active;
            return;
        }
    }

    case ReimuStoryObjectOdoruOnmyouDama: {
        switch (sequence_index) {
        case 0: {
            float *params = spawn_params;
            params[SpawnParamHeading] += 3.0;
            params[SpawnParamRadius1] += speed_0;
            speed_0 *= 0.9f;
            if (lookup_orientation_sine_quantized_abs(-params[SpawnParamHeading]) > 0.0)
                draw_layer = -1;
            else
                draw_layer = 1;
            if (owner_character->attack_state.health <= 0 || attack_state.health <= -1500) {
                float params[3] = {0.0f, 0.0f, 4.0f};
                spawn_unparented_related_object(ReimuStoryObjectOdoruOnmyouDama, position_x,
                                                position_y, facing, 1, params, 3);
                params[SpawnParamGrowth1] = 0.75f;
                params[SpawnParamVariant] = 3.0f;
                spawn_unparented_related_object(ReimuStoryObjectOdoruOnmyouDama, position_x,
                                                position_y, facing, 1, params, 3);
                for (int particle = 0; particle < 8; ++particle) {
                    params[SpawnParamHeading] =
                        static_cast<unsigned int>(selector_random_roll(360));
                    params[SpawnParamSpeed] =
                        static_cast<float>(static_cast<unsigned int>(selector_random_roll(20))) +
                        5.0;
                    params[SpawnParamVariant] = 5.0f;
                    spawn_unparented_related_object(ReimuStoryObjectOdoruOnmyouDama, position_x,
                                                    position_y, facing, 1, params, 3);
                }
                --active;
                return;
            }
            rotation_z += 2.0;
            position_x = lookup_orientation_cosine_quantized_abs(-spawn_params[SpawnParamHeading]) *
                             spawn_params[SpawnParamRadius1] * facing +
                         owner_character->position_x;
            position_y = lookup_orientation_sine_quantized_abs(-spawn_params[SpawnParamHeading]) *
                             spawn_params[SpawnParamRadius1] * 0.2f +
                         (owner_character->position_y + 100.0);
            if (owner_character->flag_0 == 1) {
                float params[4];
                params[SpawnParamHeading] = 0.0f;
                params[SpawnParamGrowth1] = 0.75f;
                params[SpawnParamVariant] = 3.0f;
                params[SpawnParamLimit3] = 0.0f;
                spawn_unparented_related_object(ReimuStoryObjectOdoruOnmyouDama, position_x,
                                                position_y, facing, 1, params, 3);
                params[SpawnParamHeading] = spawn_params[SpawnParamHeading];
                params[SpawnParamHealth1] = attack_state.health * 0.25;
                params[SpawnParamVariant] = 1.0f;
                params[SpawnParamLimit3] = spawn_params[SpawnParamLimit3];
                spawn_unparented_related_object(ReimuStoryObjectOdoruOnmyouDama, position_x,
                                                position_y, facing, 1, params, 4);
                --active;
                return;
            }
            break;
        }
        case 1: {
            if (attack_state.collision_result == th105::CollisionGrazed) {
                ++attack_state.remaining_hits;
                attack_state.collision_result = 0;
                attack_state.health -= 20;
            }
            const float intensity = (attack_state.health + 1000) / 1000.0;
            const unsigned char color = intensity * 255.0;
            color_green = color;
            color_blue = color;
            if (attack_state.collision_result != 0 && flag_1 == 0) {
                flag_1 = 1;
                attack_state.health -= 500;
            }
            if (owner_character->attack_state.health <= 0 || attack_state.health <= -1000) {
                float health_params[3];
                health_params[SpawnParamHeading] = 0.0f;
                health_params[SpawnParamSpeed] = 0.0f;
                health_params[SpawnParamVariant] = 4.0f;
                spawn_unparented_related_object(ReimuStoryObjectOdoruOnmyouDama, position_x,
                                                position_y, facing, 1, health_params, 3);
                for (int particle = 0; particle < 8; ++particle) {
                    health_params[SpawnParamHeading] =
                        static_cast<unsigned int>(selector_random_roll(360));
                    health_params[SpawnParamSpeed] =
                        static_cast<float>(static_cast<unsigned int>(selector_random_roll(20))) +
                        5.0;
                    health_params[SpawnParamVariant] = 5.0f;
                    spawn_unparented_related_object(ReimuStoryObjectOdoruOnmyouDama, position_x,
                                                    position_y, facing, 1, health_params, 3);
                }
                health_params[SpawnParamGrowth1] = 0.75f;
                health_params[SpawnParamVariant] = 3.0f;
                spawn_unparented_related_object(ReimuStoryObjectOdoruOnmyouDama, position_x,
                                                position_y, facing, 1, health_params, 3);
                --active;
                return;
            }
            rotation_z += spin_0;
            if ((facing * velocity_x > 0.0 && position_x > 1240.0f) ||
                (facing * velocity_x < 0.0 && position_x < 40.0f))
                facing = -facing;
            velocity_y -= 0.5;
            if (position_y <= 80.0f && velocity_y < 0.0f) {
                if (count_0 < spawn_params[SpawnParamLimit3]) {
                    ++count_0;
                    flag_1 = 0;
                    attack_state.health -= 250;
                    attack_state.remaining_hits = 1;
                    attack_state.collision_result = 0;
                    velocity_y = -velocity_y * 0.95f;
                    float params[3] = {0.0f, 0.0f, 6.0f};
                    spawn_unparented_related_object(ReimuStoryObjectOdoruOnmyouDama, position_x,
                                                    stage_surface_height_at_x(this), facing, 1,
                                                    params, 3);
                } else {
                    float exhausted_params[3];
                    exhausted_params[SpawnParamHeading] = 0.0f;
                    exhausted_params[SpawnParamSpeed] = 0.0f;
                    exhausted_params[SpawnParamVariant] = 4.0f;
                    spawn_unparented_related_object(ReimuStoryObjectOdoruOnmyouDama, position_x,
                                                    position_y, facing, 1, exhausted_params, 3);
                    for (int particle = 0; particle < 8; ++particle) {
                        exhausted_params[SpawnParamHeading] =
                            static_cast<unsigned int>(selector_random_roll(360));
                        exhausted_params[SpawnParamSpeed] =
                            static_cast<float>(
                                static_cast<unsigned int>(selector_random_roll(20))) +
                            5.0;
                        exhausted_params[SpawnParamVariant] = 5.0f;
                        spawn_unparented_related_object(ReimuStoryObjectOdoruOnmyouDama, position_x,
                                                        position_y, facing, 1, exhausted_params, 3);
                    }
                    exhausted_params[SpawnParamVariant] = 3.0f;
                    exhausted_params[SpawnParamGrowth1] = 0.75f;
                    spawn_unparented_related_object(ReimuStoryObjectOdoruOnmyouDama, position_x,
                                                    position_y, facing, 1, exhausted_params, 3);
                    --active;
                    return;
                }
            }
            break;
        }
        case 3:
            scale_x += spawn_params[SpawnParamGrowth1];
            scale_y = scale_x;
            spawn_params[SpawnParamGrowth1] *= 0.95f;
            if (sequence_time >= 5) {
                if (color_alpha >= 10) {
                    color_alpha -= 10;
                    color_green -= 10;
                    color_red -= 10;
                } else {
                    --active;
                    return;
                }
            }
            break;
        case 4:
            scale_x *= 0.9f;
            scale_y = scale_x;
            if (sequence_time >= 5) {
                if (color_alpha >= 10) {
                    color_alpha -= 10;
                    color_green -= 10;
                    color_red -= 10;
                } else {
                    --active;
                    return;
                }
            }
            break;
        case 5:
            scale_x *= 0.99f;
            scale_y = scale_x;
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            spawn_params[SpawnParamSpeed] *= 0.95f;
            if (sequence_time >= 5) {
                if (color_alpha >= 10) {
                    color_alpha -= 10;
                    color_green -= 10;
                    color_red -= 10;
                } else {
                    --active;
                    return;
                }
            }
            break;
        case 6:
            scale_x += 0.05f;
            scale_y = scale_x;
            spawn_params[SpawnParamSpeed] *= 0.95f;
            if (sequence_time >= 0) {
                if (color_alpha >= 10) {
                    color_alpha -= 10;
                    color_green -= 10;
                    color_red -= 10;
                } else {
                    --active;
                    return;
                }
            }
            break;
        }
        position_x += facing * velocity_x;
        position_y += velocity_y;
        if (advance_animation())
            --active;
        return;
    }

    case Reimu::STORY_BOUNDARY_PATTERN: {
        float retirement_flash[3];
        switch (sequence_index) {
        case Reimu::INNER_BOUNDARY:
            if (owner_character->attack_state.health <= 0)
                state_0 = 2;
            if (state_0 == 0) {
                pulse_1 = lookup_orientation_sine_quantized_abs(sequence_time * 3.0) * 0.2f + 5.0;
                scale_x = (1.0 - ease_0) * pulse_1;
                scale_y = scale_x;
                ease_0 *= 0.95f;
                owner_character->inner_boundary_min_x = position_x - scale_x * 45.0;
                owner_character->inner_boundary_max_x = scale_x * 45.0 + position_x;
                owner_character->inner_boundary_max_y = scale_x * 45.0 + position_y;
                owner_character->inner_boundary_min_y = position_y - scale_x * 45.0;
            }
            if (state_0 == 2) {
                scale_x += 0.1f;
                scale_y = scale_x;
                if (color_alpha >= 10) {
                    color_alpha -= 10;
                    color_green -= 10;
                    color_blue -= 10;
                } else {
                    --active;
                    return;
                }
            }
            break;
        case Reimu::OUTER_BOUNDARY:
            if (owner_character->attack_state.health <= 0)
                state_0 = 2;
            if (state_0 == 0) {
                pulse_1 = lookup_orientation_sine_quantized_abs(sequence_time * 2.0) * 0.5 + 10.0;
                scale_x = (1.0 - ease_0) * pulse_1;
                scale_y = scale_x;
                ease_0 *= 0.95f;
                owner_character->outer_boundary_min_x = position_x - scale_x * 45.0;
                owner_character->outer_boundary_max_x = scale_x * 45.0 + position_x;
                owner_character->outer_boundary_max_y = scale_x * 45.0 + position_y;
                owner_character->outer_boundary_min_y = position_y - scale_x * 45.0;
            }
            if (state_0 == 2) {
                scale_x += 0.1f;
                scale_y = scale_x;
                if (color_alpha >= 10) {
                    color_alpha -= 10;
                    color_green -= 10;
                    color_blue -= 10;
                } else {
                    --active;
                    return;
                }
            }
            break;
        case Reimu::CROSSING_SHOT: {
            if (attack_state.collision_result != 0 || owner_character->attack_state.health <= 0) {
                retirement_flash[SpawnParamHeading] = 0.0f;
                retirement_flash[SpawnParamSpeed] = 0.0f;
                retirement_flash[SpawnParamVariant] = 3.0f;
                spawn_unparented_related_object(Reimu::STORY_BOUNDARY_PATTERN, position_x,
                                                position_y, facing, 1, retirement_flash, 3);
                --active;
                return;
            }
            double directed_x_heading = facing;
            directed_x_heading *= velocity_x;
            rotation_z = atan2_degrees(velocity_y, directed_x_heading);
            // A crossing flips the velocity and wraps the shot to the opposite edge.
            if (state_0 == 0) {
                if (velocity_y > 0.0 && position_y > owner_character->inner_boundary_max_y) {
                    velocity_y = -velocity_y;
                    float flash[3] = {0.0f, 0.0f, 3.0f};
                    spawn_unparented_related_object(Reimu::STORY_BOUNDARY_PATTERN, position_x,
                                                    position_y, facing, 1, flash, 3);
                    position_y = owner_character->inner_boundary_min_y;
                    state_0 = 1;
                    spawn_unparented_related_object(Reimu::STORY_BOUNDARY_PATTERN, position_x,
                                                    position_y, facing, 1, flash, 3);
                }
                if (velocity_y < 0.0 && position_y < owner_character->inner_boundary_min_y) {
                    velocity_y = -velocity_y;
                    float flash[3] = {0.0f, 0.0f, 3.0f};
                    spawn_unparented_related_object(Reimu::STORY_BOUNDARY_PATTERN, position_x,
                                                    position_y, facing, 1, flash, 3);
                    position_y = owner_character->inner_boundary_max_y;
                    state_0 = 1;
                    spawn_unparented_related_object(Reimu::STORY_BOUNDARY_PATTERN, position_x,
                                                    position_y, facing, 1, flash, 3);
                }
                double directed_x_inner_right = facing;
                directed_x_inner_right *= velocity_x;
                if (directed_x_inner_right > 0.0 &&
                    position_x > owner_character->inner_boundary_max_x) {
                    velocity_x = -velocity_x;
                    float flash[3] = {0.0f, 0.0f, 3.0f};
                    spawn_unparented_related_object(Reimu::STORY_BOUNDARY_PATTERN, position_x,
                                                    position_y, facing, 1, flash, 3);
                    position_x = owner_character->inner_boundary_min_x;
                    state_0 = 1;
                    spawn_unparented_related_object(Reimu::STORY_BOUNDARY_PATTERN, position_x,
                                                    position_y, facing, 1, flash, 3);
                }
                double directed_x_inner_left = facing;
                directed_x_inner_left *= velocity_x;
                if (directed_x_inner_left < 0.0 &&
                    position_x < owner_character->inner_boundary_min_x) {
                    velocity_x = -velocity_x;
                    float flash[3] = {0.0f, 0.0f, 3.0f};
                    spawn_unparented_related_object(Reimu::STORY_BOUNDARY_PATTERN, position_x,
                                                    position_y, facing, 1, flash, 3);
                    position_x = owner_character->inner_boundary_max_x;
                    state_0 = 1;
                    spawn_unparented_related_object(Reimu::STORY_BOUNDARY_PATTERN, position_x,
                                                    position_y, facing, 1, flash, 3);
                }
            }
            if ((g_battle_difficulty == DifficultyLunatic ||
                 g_battle_difficulty == DifficultyHard) &&
                state_0 == 1) {
                if (velocity_y > 0.0 && position_y > owner_character->outer_boundary_max_y) {
                    velocity_y = -velocity_y;
                    float flash[3] = {0.0f, 0.0f, 3.0f};
                    spawn_unparented_related_object(Reimu::STORY_BOUNDARY_PATTERN, position_x,
                                                    position_y, facing, 1, flash, 3);
                    position_y = owner_character->outer_boundary_min_y;
                    state_0 = 2;
                    spawn_unparented_related_object(Reimu::STORY_BOUNDARY_PATTERN, position_x,
                                                    position_y, facing, 1, flash, 3);
                }
                if (velocity_y < 0.0 && position_y < owner_character->outer_boundary_min_y) {
                    velocity_y = -velocity_y;
                    float flash[3] = {0.0f, 0.0f, 3.0f};
                    spawn_unparented_related_object(Reimu::STORY_BOUNDARY_PATTERN, position_x,
                                                    position_y, facing, 1, flash, 3);
                    position_y = owner_character->outer_boundary_max_y;
                    state_0 = 2;
                    spawn_unparented_related_object(Reimu::STORY_BOUNDARY_PATTERN, position_x,
                                                    position_y, facing, 1, flash, 3);
                }
                double directed_x_outer_right = facing;
                directed_x_outer_right *= velocity_x;
                if (directed_x_outer_right > 0.0 &&
                    position_x > owner_character->outer_boundary_max_x) {
                    velocity_x = -velocity_x;
                    float flash[3] = {0.0f, 0.0f, 3.0f};
                    spawn_unparented_related_object(Reimu::STORY_BOUNDARY_PATTERN, position_x,
                                                    position_y, facing, 1, flash, 3);
                    position_x = owner_character->outer_boundary_min_x;
                    state_0 = 2;
                    spawn_unparented_related_object(Reimu::STORY_BOUNDARY_PATTERN, position_x,
                                                    position_y, facing, 1, flash, 3);
                }
                double directed_x_outer_left = facing;
                directed_x_outer_left *= velocity_x;
                if (directed_x_outer_left < 0.0 &&
                    position_x < owner_character->outer_boundary_min_x) {
                    velocity_x = -velocity_x;
                    float flash[3] = {0.0f, 0.0f, 3.0f};
                    spawn_unparented_related_object(Reimu::STORY_BOUNDARY_PATTERN, position_x,
                                                    position_y, facing, 1, flash, 3);
                    position_x = owner_character->outer_boundary_max_x;
                    state_0 = 2;
                    spawn_unparented_related_object(Reimu::STORY_BOUNDARY_PATTERN, position_x,
                                                    position_y, facing, 1, flash, 3);
                }
            }
            if (position_x > 1380.0 || position_x < -100.0 || position_y < -200.0 ||
                position_y > 900.0) {
                --active;
                return;
            }
            break;
        }
        case Reimu::EDGE_FLASH:
            scale_x *= 0.9f;
            scale_y = scale_x;
            if (sequence_time >= 5) {
                if (color_alpha < 10) {
                    --active;
                    return;
                }
                color_alpha -= 10;
            }
            break;
        }
        position_x += facing * velocity_x;
        position_y += velocity_y;
        {
            if (advance_animation())
                --active;
            return;
        }
    }

    case ReimuStoryObjectShinreiHouju: {
        float story_shinrei_houju_health_params[3];
        float story_shinrei_houju_burst_params[3];
        if (attack_state.collision_result == th105::CollisionClashOverpowered) {
            --active;
            return;
        }
        switch (sequence_index) {
        case 0:
        case 1:
        case 2:
            count_projectile_graze(0);
            rotation_z += 10.0;
            if (owner_character->attack_state.health <= 0) {
                story_shinrei_houju_health_params[SpawnParamHeading] = 0.0f;
                story_shinrei_houju_health_params[SpawnParamGrowth1] = 0.0f;
                story_shinrei_houju_health_params[SpawnParamVariant] = sequence_index + 6.0;
                spawn_unparented_related_object(ReimuStoryObjectShinreiHouju, position_x,
                                                position_y, facing, 1,
                                                story_shinrei_houju_health_params, 3);
                --active;
                return;
            }
            if (flag_0 == 0) {
                spawn_params[SpawnParamSpeed] *= 0.95f;
                set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                if (sequence_time >= 40) {
                    attack_state.remaining_hits = 1;
                    attack_state.collision_result = 0;
                    velocity_x = 0.0f;
                    velocity_y = 0.0f;
                    flag_0 = 1;
                    sequence_time = 0;
                }
                if (sequence_time % 10 == 0) {
                    float params[3];
                    params[SpawnParamHeading] =
                        static_cast<unsigned int>(selector_random_roll(360));
                    params[SpawnParamSpeed] =
                        static_cast<float>(static_cast<unsigned int>(selector_random_roll(30))) *
                            0.1f +
                        2.0;
                    params[SpawnParamVariant] = sequence_index + 3.0;
                    spawn_unparented_related_object(ReimuStoryObjectShinreiHouju, position_x,
                                                    position_y, facing, 1, params, 3);
                }
            }
            if (flag_0 == 1 && owner_character->current_action == ReimuShinreiHoujuPattern &&
                owner_character->sequence_index == 6) {
                const int axis = selector_random_roll(2);
                const float width =
                    static_cast<float>(static_cast<unsigned int>(selector_random_roll(120))) * 0.1f;
                switch (g_battle_difficulty) {
                case DifficultyNormal:
                    for (float sector = 0.0f; sector < 2.0f; sector += 1.0f) {
                        if (axis == 0)
                            story_shinrei_houju_burst_params[SpawnParamHeading] =
                                sector * 180.0 + 90.0;
                        else
                            story_shinrei_houju_burst_params[SpawnParamHeading] = sector * 180.0;
                        story_shinrei_houju_burst_params[SpawnParamSpeed] = width;
                        story_shinrei_houju_burst_params[SpawnParamVariant] = sequence_index;
                        spawn_unparented_related_object(ReimuStoryObjectShinreiHoujuChild,
                                                        position_x, position_y, facing, 1,
                                                        story_shinrei_houju_burst_params, 3);
                    }
                    break;
                case DifficultyHard:
                    for (float sector = 0.0f; sector < 4.0f; sector += 1.0f) {
                        story_shinrei_houju_burst_params[SpawnParamHeading] = sector * 90.0;
                        story_shinrei_houju_burst_params[SpawnParamSpeed] = width;
                        story_shinrei_houju_burst_params[SpawnParamVariant] = sequence_index;
                        spawn_unparented_related_object(ReimuStoryObjectShinreiHoujuChild,
                                                        position_x, position_y, facing, 1,
                                                        story_shinrei_houju_burst_params, 3);
                    }
                    break;
                case DifficultyLunatic:
                    for (float sector = 0.0f; sector < 4.0f; sector += 1.0f) {
                        story_shinrei_houju_burst_params[SpawnParamHeading] = sector * 90.0;
                        story_shinrei_houju_burst_params[SpawnParamSpeed] = width;
                        story_shinrei_houju_burst_params[SpawnParamVariant] = sequence_index;
                        spawn_unparented_related_object(ReimuStoryObjectShinreiHoujuChild,
                                                        position_x, position_y, facing, 1,
                                                        story_shinrei_houju_burst_params, 3);
                    }
                    break;
                }
                story_shinrei_houju_burst_params[SpawnParamHeading] = 0.0f;
                story_shinrei_houju_burst_params[SpawnParamGrowth1] = 0.5f;
                story_shinrei_houju_burst_params[SpawnParamVariant] = sequence_index + 6.0;
                spawn_unparented_related_object(ReimuStoryObjectShinreiHouju, position_x,
                                                position_y, facing, 1,
                                                story_shinrei_houju_burst_params, 3);
                --active;
                return;
            }
            break;
        case 3:
        case 4:
        case 5:
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            spawn_params[SpawnParamSpeed] *= 0.99f;
            scale_x *= 0.9f;
            scale_y = scale_x;
            if (color_alpha < 10) {
                --active;
                return;
            }
            color_alpha -= 10;
            break;
        case 6:
        case 7:
        case 8:
            scale_x += spawn_params[SpawnParamGrowth1];
            scale_y = scale_x;
            spawn_params[SpawnParamGrowth1] *= 0.92f;
            if (color_alpha < 10) {
                --active;
                return;
            }
            color_alpha -= 10;
            break;
        }
        position_x += facing * velocity_x;
        position_y += velocity_y;
        if (position_x > 1680.0 || position_x < -400.0 || position_y > 1480.0 ||
            position_y < -520.0) {
            --active;
            return;
        }
        {
            if (advance_animation())
                --active;
            return;
        }
    }

    case ReimuStoryObjectShinreiHoujuChild:
        if (attack_state.collision_result == th105::CollisionClashOverpowered) {
            --active;
            return;
        }
        switch (sequence_index) {
        case 0:
        case 1:
        case 2:
            count_projectile_graze(0);
            rotation_z += 10.0;
            if (owner_character->attack_state.health <= 0 || attack_state.remaining_hits <= 0) {
                float params[3];
                for (int particle = 0; particle < 4; ++particle) {
                    params[SpawnParamHeading] =
                        static_cast<unsigned int>(selector_random_roll(360));
                    params[SpawnParamSpeed] =
                        static_cast<float>(static_cast<unsigned int>(selector_random_roll(100))) *
                            0.1f +
                        5.0;
                    params[SpawnParamVariant] = sequence_index + 3.0;
                    spawn_unparented_related_object(ReimuStoryObjectShinreiHoujuChild, position_x,
                                                    position_y, facing, 1, params, 3);
                }
                {
                    --active;
                    return;
                }
            }
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            spawn_params[SpawnParamSpeed] += 0.15f;
            if (sequence_time % 10 == 0) {
                float params[3];
                params[SpawnParamHeading] = static_cast<unsigned int>(selector_random_roll(360));
                params[SpawnParamSpeed] =
                    static_cast<float>(static_cast<unsigned int>(selector_random_roll(30))) * 0.1f +
                    2.0;
                params[SpawnParamVariant] = sequence_index + 3.0;
                spawn_unparented_related_object(ReimuStoryObjectShinreiHouju, position_x,
                                                position_y, facing, 1, params, 3);
            }
            break;
        case 3:
        case 4:
        case 5:
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            spawn_params[SpawnParamSpeed] *= 0.98f;
            scale_x *= 0.9f;
            scale_y = scale_x;
            if (color_alpha < 10) {
                --active;
                return;
            }
            color_alpha -= 10;
            break;
        }
        position_x += facing * velocity_x;
        position_y += velocity_y;
        if (position_x > 1680.0 || position_x < -400.0 || position_y > 1480.0 ||
            position_y < -520.0) {
            --active;
            return;
        }
        {
            if (advance_animation())
                --active;
            return;
        }

    case ReimuStoryObjectKyoukaiMikoA:
        switch (sequence_index) {
        case 0:
            rotation_z += spawn_params[SpawnParamSpin1];
            if (owner_character->attack_state.health <= 7500 && state_0 != 2) {
                state_0 = 2;
                float params[3] = {rotation_z, 0.0f, 2.0f};
                spawn_unparented_related_object(ReimuStoryObjectKyoukaiMikoA, position_x,
                                                position_y, facing, 1, params, 3);
                params[SpawnParamVariant] = 3.0f;
                spawn_unparented_related_object(ReimuStoryObjectKyoukaiMikoA, position_x,
                                                position_y, facing, 1, params, 3);
                owner_character->play_shared_sound(th105::SystemSoundBorderCrash);
            }
            if (state_0 == 0) {
                pulse_1 = lookup_orientation_sine_quantized_abs(sequence_time * 3.0) * 0.2f + 1.0;
                scale_x = (1.0 - ease_0) * pulse_1;
                scale_y = scale_x;
                ease_0 *= 0.95f;
                if (owner_character->delay_3 == 0) {
                    sequence_time = 0;
                    state_0 = 1;
                }
            }
            if (state_0 == 1 && owner_character->state_4 == 0) {
                // Four packets remain alive through the shared second spawn/wave.
                float mode_0_params[3], mode_1_params[3];
                float mode_2_params[3], mode_3_params[3];
                switch (g_battle_difficulty) {
                case DifficultyLunatic:
                    if (sequence_time % 150 == 0) {
                        mode_3_params[SpawnParamHeading] = rotation_z;
                        mode_3_params[SpawnParamSpeed] = 2.0f;
                        mode_3_params[SpawnParamVariant] = 4.0f;
                        spawn_unparented_related_object(ReimuStoryObjectKyoukaiMikoA, position_x,
                                                        position_y, facing, 1, mode_3_params, 3);
                        mode_3_params[SpawnParamVariant] = 5.0f;
                        spawn_unparented_related_object(ReimuStoryObjectKyoukaiMikoA, position_x,
                                                        position_y, facing, 1, mode_3_params, 3);
                        owner_character->play_character_sound(19);
                    }
                    break;
                case DifficultyHard:
                    if (sequence_time % 210 == 0) {
                        mode_2_params[SpawnParamHeading] = rotation_z;
                        mode_2_params[SpawnParamSpeed] = 2.0f;
                        mode_2_params[SpawnParamVariant] = 4.0f;
                        spawn_unparented_related_object(ReimuStoryObjectKyoukaiMikoA, position_x,
                                                        position_y, facing, 1, mode_2_params, 3);
                        mode_2_params[SpawnParamVariant] = 5.0f;
                        spawn_unparented_related_object(ReimuStoryObjectKyoukaiMikoA, position_x,
                                                        position_y, facing, 1, mode_2_params, 3);
                        owner_character->play_character_sound(19);
                    }
                    break;
                case DifficultyNormal:
                    if (sequence_time % 240 == 0) {
                        mode_1_params[SpawnParamHeading] = rotation_z;
                        mode_1_params[SpawnParamSpeed] = 2.0f;
                        mode_1_params[SpawnParamVariant] = 4.0f;
                        spawn_unparented_related_object(ReimuStoryObjectKyoukaiMikoA, position_x,
                                                        position_y, facing, 1, mode_1_params, 3);
                        mode_1_params[SpawnParamVariant] = 5.0f;
                        spawn_unparented_related_object(ReimuStoryObjectKyoukaiMikoA, position_x,
                                                        position_y, facing, 1, mode_1_params, 3);
                        owner_character->play_character_sound(19);
                    }
                    break;
                case DifficultyEasy:
                    if (sequence_time % 270 == 0) {
                        mode_0_params[SpawnParamHeading] = rotation_z;
                        mode_0_params[SpawnParamSpeed] = 2.0f;
                        mode_0_params[SpawnParamVariant] = 4.0f;
                        spawn_unparented_related_object(ReimuStoryObjectKyoukaiMikoA, position_x,
                                                        position_y, facing, 1, mode_0_params, 3);
                        mode_0_params[SpawnParamVariant] = 5.0f;
                        spawn_unparented_related_object(ReimuStoryObjectKyoukaiMikoA, position_x,
                                                        position_y, facing, 1, mode_0_params, 3);
                        owner_character->play_character_sound(19);
                    }
                    break;
                }
            }
            if (state_0 == 2) {
                scale_x += 0.1f;
                scale_y = scale_x;
                if (color_alpha < 10) {
                    --active;
                    return;
                }
                color_alpha -= 10;
                color_green -= 10;
                color_blue -= 10;
            }
            break;
        case 2:
            if (color_green >= 5) {
                color_green -= 5;
                color_red -= 5;
            } else {
                color_green = 0;
                color_red = 0;
            }
            break;
        case 3:
            rotation_z += 8.0;
            scale_x += 0.2f;
            scale_y = scale_x;
            if (color_alpha < 10) {
                --active;
                return;
            }
            color_alpha -= 10;
            break;
        case 4:
            if (owner_character->attack_state.health <= 7500)
                state_0 = 1;
            spawn_params[SpawnParamSpeed] += 0.1f;
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            rotation_z += 2.0;
            count_projectile_graze(0);
            count_recoverable_clash(0);
            if (attack_state.collision_result != 0) {
                if (count_1 >= 10) {
                    count_1 = 0;
                    attack_state.collision_result = 0;
                    attack_state.remaining_hits = 1;
                }
                ++count_1;
            }
            if (state_0 == 1) {
                attack_state.remaining_hits = 0;
                scale_x += 0.05f;
                scale_y = scale_x;
                if (color_alpha < 10) {
                    --active;
                    return;
                }
                color_alpha -= 10;
            }
            if (position_x >= 1800.0 || position_x < -520.0f || position_y > 1400.0f ||
                position_y < -800.0) {
                --active;
                return;
            }
            break;
        case 5:
            scale_x += 0.1f;
            scale_y = scale_x;
            if (color_alpha < 10) {
                --active;
                return;
            }
            color_alpha -= 10;
            break;
        }
        position_x += facing * velocity_x;
        position_y += velocity_y;
        {
            if (advance_animation())
                --active;
            if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 3)
                --active;
            return;
        }

    case ReimuStoryObjectKyoukaiMikoB:
        switch (sequence_index) {
        case 0:
            rotation_z += spawn_params[SpawnParamSpin1];
            if (owner_character->attack_state.health <= 5000 && state_0 != 2) {
                state_0 = 2;
                float params[3] = {rotation_z, 0.0f, 2.0f};
                spawn_unparented_related_object(ReimuStoryObjectKyoukaiMikoB, position_x,
                                                position_y, facing, 1, params, 3);
                params[SpawnParamVariant] = 3.0f;
                spawn_unparented_related_object(ReimuStoryObjectKyoukaiMikoB, position_x,
                                                position_y, facing, 1, params, 3);
                owner_character->play_shared_sound(th105::SystemSoundBorderCrash);
            }
            if (state_0 == 0) {
                pulse_1 = lookup_orientation_sine_quantized_abs(sequence_time * 3.0) * 0.2f + 1.0;
                scale_x = (1.0 - ease_0) * pulse_1;
                scale_y = scale_x;
                ease_0 *= 0.95f;
                if (owner_character->delay_3 == 0) {
                    sequence_time = 0;
                    state_0 = 1;
                }
            }
            if (state_0 == 1 && owner_character->state_4 == 1) {
                switch (g_battle_difficulty) {
                case DifficultyLunatic:
                    if (sequence_time % 135 == 0) {
                        float params[3];
                        for (float sector = 0.0f; sector < 8.0f; sector += 1.0f) {
                            params[SpawnParamHeading] = sector * 45.0 + rotation_z;
                            params[SpawnParamSpeed] = 10.0f;
                            params[SpawnParamVariant] = 4.0f;
                            spawn_unparented_related_object(ReimuStoryObjectKyoukaiMikoB,
                                                            position_x, position_y, facing, 1,
                                                            params, 3);
                        }
                        params[SpawnParamHeading] = rotation_z;
                        params[SpawnParamVariant] = 5.0f;
                        spawn_unparented_related_object(ReimuStoryObjectKyoukaiMikoB, position_x,
                                                        position_y, facing, 1, params, 3);
                        owner_character->play_character_sound(19);
                    }
                    break;
                case DifficultyHard:
                    if (sequence_time % 165 == 0) {
                        float params[3];
                        for (float sector = 0.0f; sector < 4.0f; sector += 1.0f) {
                            params[SpawnParamHeading] = sector * 90.0 + rotation_z;
                            params[SpawnParamSpeed] = 10.0f;
                            params[SpawnParamVariant] = 4.0f;
                            spawn_unparented_related_object(ReimuStoryObjectKyoukaiMikoB,
                                                            position_x, position_y, facing, 1,
                                                            params, 3);
                        }
                        params[SpawnParamHeading] = rotation_z;
                        params[SpawnParamVariant] = 5.0f;
                        spawn_unparented_related_object(ReimuStoryObjectKyoukaiMikoB, position_x,
                                                        position_y, facing, 1, params, 3);
                        owner_character->play_character_sound(19);
                    }
                    break;
                case DifficultyNormal:
                    if (sequence_time % 195 == 0) {
                        float params[3];
                        for (float sector = 0.0f; sector < 4.0f; sector += 1.0f) {
                            params[SpawnParamHeading] = sector * 90.0 + rotation_z;
                            params[SpawnParamSpeed] = 10.0f;
                            params[SpawnParamVariant] = 4.0f;
                            spawn_unparented_related_object(ReimuStoryObjectKyoukaiMikoB,
                                                            position_x, position_y, facing, 1,
                                                            params, 3);
                        }
                        params[SpawnParamHeading] = rotation_z;
                        params[SpawnParamVariant] = 5.0f;
                        spawn_unparented_related_object(ReimuStoryObjectKyoukaiMikoB, position_x,
                                                        position_y, facing, 1, params, 3);
                        owner_character->play_character_sound(19);
                    }
                    break;
                case DifficultyEasy:
                    if (sequence_time % 225 == 0) {
                        float params[3];
                        for (float sector = 0.0f; sector < 2.0f; sector += 1.0f) {
                            params[SpawnParamHeading] = sector * 180.0 + rotation_z;
                            params[SpawnParamSpeed] = 10.0f;
                            params[SpawnParamVariant] = 4.0f;
                            spawn_unparented_related_object(ReimuStoryObjectKyoukaiMikoB,
                                                            position_x, position_y, facing, 1,
                                                            params, 3);
                        }
                        params[SpawnParamHeading] = rotation_z;
                        params[SpawnParamVariant] = 5.0f;
                        spawn_unparented_related_object(ReimuStoryObjectKyoukaiMikoB, position_x,
                                                        position_y, facing, 1, params, 3);
                        owner_character->play_character_sound(19);
                    }
                    break;
                }
            }
            if (state_0 == 2) {
                scale_x += 0.1f;
                scale_y = scale_x;
                if (color_alpha < 10) {
                    --active;
                    return;
                }
                color_alpha -= 10;
                color_green -= 10;
                color_blue -= 10;
            }
            break;
        case 2:
            if (color_green >= 5) {
                color_green -= 5;
                color_red -= 5;
            } else {
                color_green = 0;
                color_red = 0;
            }
            break;
        case 3:
            rotation_z += 8.0;
            scale_x += 0.2f;
            scale_y = scale_x;
            if (color_alpha < 10) {
                --active;
                return;
            }
            color_alpha -= 10;
            break;
        case 4:
            if (owner_character->attack_state.health <= 5000)
                state_0 = 2;
            if (state_0 == 0) {
                if (color_alpha < 250)
                    color_alpha += 5;
                else {
                    color_alpha = 255;
                    attack_state.remaining_hits = 1;
                    state_0 = 1;
                }
            }
            scale_x += 0.05f;
            if (scale_x > 1.0f)
                scale_x = 1.0f;
            spawn_params[SpawnParamSpeed] *= 0.95f;
            if (spawn_params[SpawnParamSpeed] <= 4.0f)
                spawn_params[SpawnParamSpeed] = 4.0f;
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            count_projectile_graze(0);
            count_recoverable_clash(0);
            if (attack_state.collision_result != 0) {
                if (count_1 >= 10) {
                    count_1 = 0;
                    attack_state.collision_result = 0;
                    attack_state.remaining_hits = 1;
                }
                ++count_1;
            }
            if (state_0 == 2) {
                attack_state.remaining_hits = 0;
                if (color_alpha < 10) {
                    --active;
                    return;
                }
                color_alpha -= 10;
                color_green -= 10;
                color_red -= 10;
            }
            if (position_x >= 1800.0 || position_x < -520.0f || position_y > 1400.0f ||
                position_y < -800.0)
                state_0 = 2;
            break;
        case 5:
            scale_x += 0.1f;
            scale_y = scale_x;
            if (color_alpha < 10) {
                --active;
                return;
            }
            color_alpha -= 10;
            break;
        }
        position_x += facing * velocity_x;
        position_y += velocity_y;
        if (advance_animation())
            --active;
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 3) {
            --active;
            return;
        }
        return;

    case ReimuStoryObjectKyoukaiMikoC:
        switch (sequence_index) {
        case 0:
            rotation_z += spawn_params[SpawnParamSpin1];
            if (owner_character->attack_state.health <= 2500 && state_0 != 2) {
                state_0 = 2;
                float params[3] = {rotation_z, 0.0f, 2.0f};
                spawn_unparented_related_object(ReimuStoryObjectKyoukaiMikoC, position_x,
                                                position_y, facing, 1, params, 3);
                params[SpawnParamVariant] = 3.0f;
                spawn_unparented_related_object(ReimuStoryObjectKyoukaiMikoC, position_x,
                                                position_y, facing, 1, params, 3);
                owner_character->play_shared_sound(th105::SystemSoundBorderCrash);
            }
            if (state_0 == 0) {
                pulse_1 = lookup_orientation_sine_quantized_abs(sequence_time * 3.0) * 0.2f + 1.0;
                scale_x = (1.0 - ease_0) * pulse_1;
                scale_y = scale_x;
                ease_0 *= 0.95f;
                if (owner_character->delay_3 == 0) {
                    sequence_time = 0;
                    state_0 = 1;
                }
            }
            if (state_0 == 1 && owner_character->state_4 == 2) {
                switch (g_battle_difficulty) {
                case DifficultyLunatic:
                    if (sequence_time % 170 == 0) {
                        const Character *const followed = attack_state.opponent;
                        const float base_angle =
                            -atan2_degrees(followed->position_y + 100.0 - position_y,
                                           (followed->position_x - position_x) * facing);
                        float params[3];
                        for (float sector = 0.0f; sector < 4.0f; sector += 1.0f) {
                            params[SpawnParamHeading] = sector * 90.0 + base_angle;
                            params[SpawnParamSpeed] = 6.0f;
                            params[SpawnParamVariant] = 4.0f;
                            spawn_unparented_related_object(ReimuStoryObjectKyoukaiMikoC,
                                                            position_x, position_y, facing, 1,
                                                            params, 3);
                        }
                        owner_character->play_character_sound(19);
                    }
                    break;
                case DifficultyHard:
                    if (sequence_time % 200 == 0) {
                        const Character *const followed = attack_state.opponent;
                        const float base_angle =
                            -atan2_degrees(followed->position_y + 100.0 - position_y,
                                           (followed->position_x - position_x) * facing);
                        float params[3];
                        for (float sector = 0.0f; sector < 4.0f; sector += 1.0f) {
                            params[SpawnParamHeading] = sector * 90.0 + base_angle - 90.0;
                            params[SpawnParamSpeed] = 6.0f;
                            params[SpawnParamVariant] = 4.0f;
                            spawn_unparented_related_object(ReimuStoryObjectKyoukaiMikoC,
                                                            position_x, position_y, facing, 1,
                                                            params, 3);
                        }
                        owner_character->play_character_sound(19);
                    }
                    break;
                case DifficultyNormal:
                    if (sequence_time % 210 == 0) {
                        const Character *const followed = attack_state.opponent;
                        atan2_degrees(followed->position_y + 100.0 - position_y,
                                      (followed->position_x - position_x) * facing);
                        float params[3];
                        for (float sector = 0.0f; sector < 2.0f; sector += 1.0f) {
                            params[SpawnParamHeading] = sector * 180.0 + rotation_z;
                            params[SpawnParamSpeed] = 6.0f;
                            params[SpawnParamVariant] = 4.0f;
                            spawn_unparented_related_object(ReimuStoryObjectKyoukaiMikoC,
                                                            position_x, position_y, facing, 1,
                                                            params, 3);
                        }
                        owner_character->play_character_sound(19);
                    }
                    break;
                case DifficultyEasy:
                    if (sequence_time % 225 == 0) {
                        const Character *const followed = attack_state.opponent;
                        const float base_angle =
                            -atan2_degrees(followed->position_y + 100.0 - position_y,
                                           (followed->position_x - position_x) * facing);
                        float params[3];
                        for (float sector = 0.0f; sector < 1.0f; sector += 1.0f) {
                            params[SpawnParamHeading] = base_angle;
                            params[SpawnParamSpeed] = 6.0f;
                            params[SpawnParamVariant] = 4.0f;
                            spawn_unparented_related_object(ReimuStoryObjectKyoukaiMikoC,
                                                            position_x, position_y, facing, 1,
                                                            params, 3);
                        }
                        owner_character->play_character_sound(19);
                    }
                    break;
                }
            }
            if (state_0 == 2) {
                scale_x += 0.1f;
                scale_y = scale_x;
                if (color_alpha >= 10) {
                    color_alpha -= 10;
                } else {
                    --active;
                    return;
                }
                color_green -= 10;
                color_blue -= 10;
            }
            break;
        case 2:
            if (color_green >= 5) {
                color_green -= 5;
                color_red -= 5;
            } else {
                color_green = 0;
                color_red = 0;
            }
            break;
        case 3:
            rotation_z += 8.0;
            scale_x += 0.2f;
            scale_y = scale_x;
            if (color_alpha >= 10) {
                color_alpha -= 10;
            } else {
                --active;
                return;
            }
            break;
        case 4:
            rotation_z += 8.0;
            if (state_0 <= 1 && owner_character->attack_state.health <= 2500) {
                state_0 = 2;
                attack_state.remaining_hits = 0;
            }
            if (state_0 == 0) {
                if (color_alpha <= 245)
                    color_alpha += 10;
                else {
                    color_alpha = 255;
                    attack_state.remaining_hits = 1;
                    state_0 = 1;
                }
            }
            if (state_0 == 1) {
                count_projectile_graze(0);
                if (facing * velocity_x < 0.0 && position_x < 0.0) {
                    velocity_x = -velocity_x;
                    attack_state.remaining_hits = 1;
                    attack_state.collision_result = 0;
                    next_sequence_block();
                    return;
                }
                if (facing * velocity_x > 0.0 && position_x > 1280.0f) {
                    velocity_x = -velocity_x;
                    attack_state.remaining_hits = 1;
                    attack_state.collision_result = 0;
                    next_sequence_block();
                    return;
                }
                if (velocity_y < 0.0 && position_y < 0.0) {
                    velocity_y = -velocity_y;
                    attack_state.remaining_hits = 1;
                    attack_state.collision_result = 0;
                    next_sequence_block();
                    return;
                }
                if (velocity_y > 0.0 && position_y > 900.0) {
                    velocity_y = -velocity_y;
                    attack_state.remaining_hits = 1;
                    attack_state.collision_result = 0;
                    next_sequence_block();
                    return;
                }
            }
            if (state_0 == 2) {
                if (color_alpha >= 10) {
                    color_alpha -= 10;
                } else {
                    --active;
                    return;
                }
            }
            break;
        case 5:
            rotation_z -= 8.0;
            if (state_0 <= 1 && owner_character->attack_state.health <= 2500) {
                state_0 = 2;
                attack_state.remaining_hits = 0;
            }
            if (state_0 == 0) {
                if (color_alpha <= 245)
                    color_alpha += 10;
                else {
                    color_alpha = 255;
                    attack_state.remaining_hits = 1;
                    state_0 = 1;
                }
            }
            if (state_0 == 1)
                count_projectile_graze(0);
            if (state_0 == 2) {
                if (color_alpha >= 10) {
                    color_alpha -= 10;
                } else {
                    --active;
                    return;
                }
            }
            if (position_x > 1680.0 || position_x < -400.0 || position_y > 1300.0f ||
                position_y < -300.0f) {
                --active;
                return;
            }
            break;
        }
        position_x += facing * velocity_x;
        position_y += velocity_y;
        {
            if (advance_animation())
                --active;
            if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 3)
                --active;
            return;
        }

    case ReimuStoryObjectKyoukaiMikoD: {
        float story_kyoukai_miko_d_sequence_6_params[3];
        float story_kyoukai_miko_d_sequence_7_params[3];
        switch (sequence_index) {
        case 0:
            rotation_z += spawn_params[SpawnParamSpin1];
            if (owner_character->attack_state.health <= 0 && state_0 != 2) {
                state_0 = 2;
                float params[3] = {rotation_z, 0.0f, 2.0f};
                spawn_unparented_related_object(ReimuStoryObjectKyoukaiMikoD, position_x,
                                                position_y, facing, 1, params, 3);
                params[SpawnParamVariant] = 3.0f;
                spawn_unparented_related_object(ReimuStoryObjectKyoukaiMikoD, position_x,
                                                position_y, facing, 1, params, 3);
                owner_character->play_shared_sound(th105::SystemSoundBorderCrash);
            }
            if (state_0 == 0) {
                pulse_1 = lookup_orientation_sine_quantized_abs(sequence_time * 3.0) * 0.2f + 1.0;
                scale_x = (1.0 - ease_0) * pulse_1;
                scale_y = scale_x;
                ease_0 *= 0.95f;
                if (owner_character->delay_3 == 0) {
                    sequence_time = 0;
                    state_0 = 1;
                }
            }
            if (state_0 == 1 && owner_character->state_4 == 3) {
                if (shake_1 > 0) {
                    if (shake_1 % 2 == 0) {
                        float params[3] = {aim_1, 4.0f, 6.0f};
                        spawn_unparented_related_object(ReimuStoryObjectKyoukaiMikoD, position_x,
                                                        position_y, facing, 1, params, 3);
                        owner_character->play_character_sound(1);
                        aim_1 += shake_1;
                    }
                    --shake_1;
                }
                if (shake_2 > 0) {
                    if (shake_2 % 2 == 1) {
                        float params[3] = {aim_2, 4.0f, 7.0f};
                        spawn_unparented_related_object(ReimuStoryObjectKyoukaiMikoD, position_x,
                                                        position_y, facing, 1, params, 3);
                        aim_2 -= shake_2;
                    }
                    --shake_2;
                }
                switch (g_battle_difficulty) {
                case DifficultyLunatic:
                    if (sequence_time % 240 == 60 || sequence_time % 240 == 80 ||
                        sequence_time % 240 == 100 || sequence_time % 240 == 120) {
                        float params[3];
                        params[SpawnParamHeading] =
                            static_cast<unsigned int>(selector_random_roll(360));
                        params[SpawnParamSpeed] =
                            static_cast<float>(static_cast<unsigned int>(selector_random_roll(7))) +
                            3.0;
                        params[SpawnParamVariant] = 4.0f;
                        spawn_unparented_related_object(ReimuStoryObjectKyoukaiMikoD, position_x,
                                                        position_y, facing, 1, params, 3);
                        owner_character->play_character_sound(19);
                    }
                    if (sequence_time % 240 == 70 || sequence_time % 240 == 90 ||
                        sequence_time % 240 == 110 || sequence_time % 240 == 130) {
                        float params[3];
                        params[SpawnParamHeading] =
                            static_cast<unsigned int>(selector_random_roll(360));
                        params[SpawnParamSpeed] =
                            static_cast<float>(static_cast<unsigned int>(selector_random_roll(3))) +
                            2.0;
                        params[SpawnParamVariant] = 5.0f;
                        spawn_unparented_related_object(ReimuStoryObjectKyoukaiMikoD, position_x,
                                                        position_y, facing, 1, params, 3);
                        owner_character->play_character_sound(19);
                    }
                    if (sequence_time % 150 == 0) {
                        shake_1 = 60;
                        shake_2 = 60;
                        aim_1 = static_cast<unsigned int>(selector_random_roll(360));
                        aim_2 = static_cast<unsigned int>(selector_random_roll(360));
                    }
                    break;
                case DifficultyHard:
                    if (sequence_time % 240 == 60 || sequence_time % 240 == 80 ||
                        sequence_time % 240 == 100) {
                        float params[3];
                        params[SpawnParamHeading] =
                            static_cast<unsigned int>(selector_random_roll(360));
                        params[SpawnParamSpeed] =
                            static_cast<float>(static_cast<unsigned int>(selector_random_roll(7))) +
                            3.0;
                        params[SpawnParamVariant] = 4.0f;
                        spawn_unparented_related_object(ReimuStoryObjectKyoukaiMikoD, position_x,
                                                        position_y, facing, 1, params, 3);
                        owner_character->play_character_sound(19);
                    }
                    if (sequence_time % 240 == 70 || sequence_time % 240 == 90 ||
                        sequence_time % 240 == 110) {
                        float params[3];
                        params[SpawnParamHeading] =
                            static_cast<unsigned int>(selector_random_roll(360));
                        params[SpawnParamSpeed] =
                            static_cast<float>(static_cast<unsigned int>(selector_random_roll(3))) +
                            2.0;
                        params[SpawnParamVariant] = 5.0f;
                        spawn_unparented_related_object(ReimuStoryObjectKyoukaiMikoD, position_x,
                                                        position_y, facing, 1, params, 3);
                        owner_character->play_character_sound(19);
                    }
                    if (sequence_time % 150 == 0) {
                        shake_1 = 60;
                        aim_1 = static_cast<unsigned int>(selector_random_roll(360));
                    }
                    break;
                case DifficultyNormal:
                    if (sequence_time % 240 == 60 || sequence_time % 240 == 80 ||
                        sequence_time % 240 == 100) {
                        float params[3];
                        params[SpawnParamHeading] =
                            static_cast<unsigned int>(selector_random_roll(360));
                        params[SpawnParamSpeed] =
                            static_cast<float>(static_cast<unsigned int>(selector_random_roll(7))) +
                            3.0;
                        params[SpawnParamVariant] = 4.0f;
                        spawn_unparented_related_object(ReimuStoryObjectKyoukaiMikoD, position_x,
                                                        position_y, facing, 1, params, 3);
                        owner_character->play_character_sound(19);
                    }
                    if (sequence_time % 240 == 70 || sequence_time % 240 == 90) {
                        float params[3];
                        params[SpawnParamHeading] =
                            static_cast<unsigned int>(selector_random_roll(360));
                        params[SpawnParamSpeed] =
                            static_cast<float>(static_cast<unsigned int>(selector_random_roll(3))) +
                            2.0;
                        params[SpawnParamVariant] = 5.0f;
                        spawn_unparented_related_object(ReimuStoryObjectKyoukaiMikoD, position_x,
                                                        position_y, facing, 1, params, 3);
                        owner_character->play_character_sound(19);
                    }
                    if (sequence_time % 240 == 0) {
                        shake_1 = 60;
                        aim_1 = static_cast<unsigned int>(selector_random_roll(360));
                    }
                    break;
                case DifficultyEasy:
                    if (sequence_time % 240 == 60 || sequence_time % 240 == 80) {
                        float params[3];
                        params[SpawnParamHeading] =
                            static_cast<unsigned int>(selector_random_roll(360));
                        params[SpawnParamSpeed] =
                            static_cast<float>(static_cast<unsigned int>(selector_random_roll(7))) +
                            3.0;
                        params[SpawnParamVariant] = 4.0f;
                        spawn_unparented_related_object(ReimuStoryObjectKyoukaiMikoD, position_x,
                                                        position_y, facing, 1, params, 3);
                        owner_character->play_character_sound(19);
                    }
                    if (sequence_time % 240 == 70 || sequence_time % 240 == 90) {
                        float params[3];
                        params[SpawnParamHeading] =
                            static_cast<unsigned int>(selector_random_roll(360));
                        params[SpawnParamSpeed] =
                            static_cast<float>(static_cast<unsigned int>(selector_random_roll(3))) +
                            2.0;
                        params[SpawnParamVariant] = 5.0f;
                        spawn_unparented_related_object(ReimuStoryObjectKyoukaiMikoD, position_x,
                                                        position_y, facing, 1, params, 3);
                        owner_character->play_character_sound(19);
                    }
                    break;
                }
            }
            if (state_0 == 2) {
                scale_x += 0.1f;
                scale_y = scale_x;
                if (color_alpha >= 10) {
                    color_alpha -= 10;
                } else {
                    --active;
                    return;
                }
                color_green -= 10;
                color_blue -= 10;
            }
            break;
        case 2:
            if (color_green >= 5) {
                color_green -= 5;
                color_red -= 5;
            } else {
                color_green = 0;
                color_red = 0;
            }
            break;
        case 3:
            rotation_z += 8.0;
            scale_x += 0.2f;
            scale_y = scale_x;
            if (color_alpha >= 10) {
                color_alpha -= 10;
            } else {
                --active;
                return;
            }
            break;
        case 4:
            if (owner_character->attack_state.health <= 0 || attack_state.health <= -800)
                state_0 = 1;
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            rotation_z += 2.0;
            count_projectile_graze(10);
            if (attack_state.remaining_hits <= 0)
                state_0 = 1;
            if (state_0 == 1) {
                attack_state.remaining_hits = 0;
                scale_x += 0.05f;
                scale_y = scale_x;
                if (color_alpha >= 10) {
                    color_alpha -= 10;
                } else {
                    --active;
                    return;
                }
            }
            if (position_x >= 1500.0f || position_x < -220.0 || position_y > 1100.0f ||
                position_y < -500.0) {
                --active;
                return;
            }
            break;
        case 5:
            if (owner_character->attack_state.health <= 0 || attack_state.health <= -1200)
                state_0 = 1;
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            rotation_z -= 2.0;
            count_projectile_graze(10);
            if (attack_state.remaining_hits <= 0)
                state_0 = 1;
            if (state_0 == 1) {
                attack_state.remaining_hits = 0;
                scale_x += 0.05f;
                scale_y = scale_x;
                if (color_alpha >= 10) {
                    color_alpha -= 10;
                } else {
                    --active;
                    return;
                }
            }
            if (position_x >= 1500.0f || position_x < -220.0 || position_y > 1100.0f ||
                position_y < -500.0) {
                --active;
                return;
            }
            break;
        case 6:
            if (owner_character->attack_state.health <= 0)
                state_0 = 1;
            spawn_params[SpawnParamSpeed] += 0.25;
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            rotation_z += 2.0;
            count_projectile_graze(3);
            if (attack_state.remaining_hits <= 0)
                state_0 = 1;
            if (state_0 == 1) {
                story_kyoukai_miko_d_sequence_6_params[SpawnParamHeading] = rotation_z;
                story_kyoukai_miko_d_sequence_6_params[SpawnParamGrowth1] = 0.5f;
                story_kyoukai_miko_d_sequence_6_params[SpawnParamVariant] = 8.0f;
                spawn_unparented_related_object(ReimuStoryObjectKyoukaiMikoD, position_x,
                                                position_y, facing, 1,
                                                story_kyoukai_miko_d_sequence_6_params, 3);
                --active;
                return;
            }
            if (position_x >= 1500.0f || position_x < -220.0 || position_y > 1100.0f ||
                position_y < -500.0) {
                --active;
                return;
            }
            break;
        case 7:
            if (owner_character->attack_state.health <= 0)
                state_0 = 1;
            spawn_params[SpawnParamSpeed] += 0.25;
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            rotation_z -= 2.0;
            count_projectile_graze(3);
            if (attack_state.remaining_hits <= 0)
                state_0 = 1;
            if (state_0 == 1) {
                story_kyoukai_miko_d_sequence_7_params[SpawnParamHeading] = rotation_z;
                story_kyoukai_miko_d_sequence_7_params[SpawnParamGrowth1] = 0.5f;
                story_kyoukai_miko_d_sequence_7_params[SpawnParamVariant] = 9.0f;
                spawn_unparented_related_object(ReimuStoryObjectKyoukaiMikoD, position_x,
                                                position_y, facing, 1,
                                                story_kyoukai_miko_d_sequence_7_params, 3);
                --active;
                return;
            }
            if (position_x >= 1500.0f || position_x < -220.0 || position_y > 1100.0f ||
                position_y < -500.0) {
                --active;
                return;
            }
            break;
        case 8:
            rotation_z += 10.0;
            scale_x += spawn_params[SpawnParamGrowth1];
            scale_y = scale_x;
            spawn_params[SpawnParamGrowth1] *= 0.9f;
            if (color_alpha >= 10) {
                color_alpha -= 10;
            } else {
                --active;
                return;
            }
            break;
        case 9:
            rotation_z -= 10.0;
            scale_x += spawn_params[SpawnParamGrowth1];
            scale_y = scale_x;
            spawn_params[SpawnParamGrowth1] *= 0.9f;
            if (color_alpha >= 10) {
                color_alpha -= 10;
            } else {
                --active;
                return;
            }
            break;
        }
        position_x += facing * velocity_x;
        position_y += velocity_y;
        if (advance_animation())
            --active;
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 3)
            --active;
        return;
    }

    case Reimu::KNOCKDOWN_EFFECT: {
        color_alpha = owner_character->color_alpha;
        if (sequence_index == Reimu::EFFECT_FOLLOW_TUMBLE ||
            sequence_index == Reimu::EFFECT_FOLLOW_GETUP)
            position_y = owner_character->position_y;
        else
            position_y = stage_surface_height_at_x(owner_character);
        position_x = owner_character->position_x;
        owner_character->knockdown_effect_spawned = 1;
        const Reimu *const owner = owner_character;
        if (owner->sequence_index == 0 && owner->frame_index == 0 &&
            ((owner->current_action >= FighterAirHit &&
              owner->current_action <= FighterAirHitBlownBackGroundBounce) ||
             owner->current_action == FighterAirRecoverBackward ||
             owner->current_action == FighterAirRecoverForward ||
             owner->current_action == FighterAirGuardCrush)) {
            --active;
            owner_character->knockdown_effect_spawned = 0;
            return;
        }
        if (owner->sequence_index == 0 && owner->frame_index == 0 &&
            owner->current_action >= FighterHeldDazed &&
            owner->current_action <= FighterHeldRangeEnd - 1) {
            --active;
            owner_character->knockdown_effect_spawned = 0;
            return;
        }
        if (sequence_index == Reimu::EFFECT_FOLLOW_TUMBLE &&
            (owner->current_action == FighterGroundImpact - 1 ||
             owner->current_action == FighterGroundImpact) &&
            owner->sequence_index == 3) {
            next_sequence_block();
            rotation_z = 0.0f;
            return;
        }
        if (sequence_index == Reimu::EFFECT_WAIT_ON_STAGE &&
            (owner->current_action == FighterGetUp || owner->current_action == FighterGetUpBack ||
             owner->current_action == FighterGetUpForward ||
             owner->current_action == FighterStoryReturnRight ||
             owner->current_action == FighterStorySpellDeclare + 1) &&
            owner->sequence_index == 0 && owner->frame_index == 3) {
            next_sequence_block();
            return;
        }
        if (sequence_index == Reimu::EFFECT_FOLLOW_GETUP &&
            (owner->current_action == FighterGetUp || owner->current_action == FighterGetUpBack ||
             owner->current_action == FighterGetUpForward ||
             owner->current_action == FighterStoryReturnRight) &&
            owner->sequence_index == 2) {
            --active;
            owner_character->knockdown_effect_spawned = 0;
            return;
        }
        if (sequence_index == Reimu::EFFECT_FOLLOW_TUMBLE ||
            sequence_index == Reimu::EFFECT_FOLLOW_GETUP)
            rotation_z -= 35.0;
        if (sequence_index == Reimu::EFFECT_WAIT_ON_STAGE && frame_index == 4)
            return;
        {
            if (advance_animation())
                --active;
            return;
        }
    }
    case FighterObjectParticle:
        update_ping_pong_motion_and_periodic_spawn();
        {
            if (advance_animation())
                --active;
            return;
        }

    case FighterObjectGuardBarrier:
        rotation_z += 5.0;
        if (sequence_index == 0) {
            // The owner is reread after the virtual sequence operation below.
            const Reimu *const owner = owner_character;
            if (owner->current_action > FighterCrouchingGuardFirst - 1 &&
                owner->current_action < FighterAirGuard) {
                position_x = facing * 57 + owner->position_x;
                position_y = owner->position_y + 60.0;
            }
            if (owner->current_action > FighterHitReactionLast &&
                owner->current_action < FighterCrouchingGuardFirst) {
                position_x = facing * 57 + owner->position_x;
                position_y = owner->position_y + 94.0;
            }
            if (owner->current_action == FighterAirGuard) {
                position_x = facing * 57 + owner->position_x;
                position_y = owner->position_y + 100.0;
            }
            if (owner->current_action < FighterStandingGuardFirst ||
                owner->current_action > FighterAirGuard) {
                next_sequence_block();
                owner_character->guard_barrier_spawned = 0;
            }
        }
        if (sequence_index == 1) {
            if (color_alpha >= 10) {
                color_alpha -= 10;
            } else {
                --active;
                return;
            }
        }
        {
            if (advance_animation())
                --active;
            return;
        }

    case FighterObjectStoryCarrier:
        switch (sequence_index) {
        case 0:
        case 1:
        case 2:
        case 3:
            owner_character->position_x = position_x;
            if (position_x > 1480.0f || position_x < -200.0) {
                --active;
                return;
            }
            if (sequence_index >= 1)
                velocity_y -= acceleration_y;
            break;
        case 4: {
            velocity_y -= 0.35f;
            const double projected_y = velocity_y + position_y;
            if (stage_surface_height_at_x(this) >= projected_y) {
                owner_character->story_effect_phase_done = 1;
                position_y = stage_surface_height_at_x(this);
                velocity_x = 0.0f;
                velocity_y = 0.0f;
                acceleration_y = 0.0f;
                select_sequence(5);
                return;
            }
            break;
        }
        case 6:
            if (owner_character->story_effect_resume_requested == 1) {
                next_sequence_block();
                facing = 1;
                return;
            }
            break;
        case 7:
        case 8:
            if (sequence_index >= 8)
                velocity_y -= acceleration_y;
            break;
        }
        position_x += facing * velocity_x;
        position_y += velocity_y;
        if (advance_animation())
            --active;
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 1) {
            velocity_x = 15.0f;
            velocity_y = 15.0f;
            acceleration_y = 0.2f;
        }
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 8) {
            velocity_x = 15.0f;
            velocity_y = 15.0f;
            acceleration_y = 0.2f;
        }
        return;

    default:
        advance_animation();
        return;
    }
}
