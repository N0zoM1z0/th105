#include "characters/FighterCommandBits.hpp"
#include "battle/BattleState.hpp"
#include "battle/collision/OutcomeRandom.hpp"
#include "engine/AngleLookup.hpp"
#include "battle/spell/Spell.hpp"
#include <deque>
#include "characters/RosterFighters.hpp"
#include "characters/patchouli/PatchouliActions.hpp"
#include "characters/CpuPolicyMacros.hpp"

using namespace th105;
void Patchouli::update_control_mode()
{
    --control_delay;
    primary_command_flags = 0;
    secondary_command_flags = 0;
    input_horizontal = 0;
    input_vertical = 0;
    input_a = 0;
    input_b = 0;
    input_c = 0;
    input_d = 0;
    input_ab = 0;
    input_bc = 0;
    if (current_action > FighterLastBeforeHitReaction &&
        current_action < FighterStandingGuardFirst) {
        control_step = 0;
        control_phase = 0;
        cpu_input_plan = CPU_PLAN_UNSELECTED;
        control_delay = 0;
        cpu_combo_roll = 0;
    }
    if (current_action <= FighterGuardOrRecoveryEnd - 1) {
        control_step = 0;
        cpu_combo_roll = 0;
    }
    if (hand_count < 1)
        return;
    switch (hand[0].record_id) {
    case PatchouliStoryAkibaSummer + DifficultyEasy:
    case PatchouliStoryAkibaSummer + DifficultyNormal:
    case PatchouliStoryAkibaSummer + DifficultyHard:
    case PatchouliStoryAkibaSummer + DifficultyLunatic:
        if (control_phase == 0 && IDLE_OR_STANDING) {
            set_action(FighterStorySpellDeclare);
            control_phase = 1;
            return;
        }
        if (control_phase == 1) {
            if (attack_state.opponent->attack_state.health > 0) {
                if (IDLE_OR_STANDING) {
                    face_opponent_and_flip_horizontal_velocity();
                    set_action(PatchouliAkibaSummerPattern);
                    control_phase = 1;
                    return;
                }
            } else
                control_phase = 1;
        }
        if (control_phase == 2 && attack_state.opponent->attack_state.health > 0 &&
            IDLE_OR_STANDING) {
            face_opponent_and_flip_horizontal_velocity();
            policy_x = RANDOM_BELOW(15);
            policy_y = static_cast<float>(RANDOM_BELOW(4)) + 8.0;
            policy_scale = 0.3f;
            set_action(FighterStoryJump);
            control_phase = 1;
            return;
        }
        return;
    case PatchouliStoryJellyfishPrincess + DifficultyEasy:
    case PatchouliStoryJellyfishPrincess + DifficultyNormal:
    case PatchouliStoryJellyfishPrincess + DifficultyHard:
    case PatchouliStoryJellyfishPrincess + DifficultyLunatic: {
        float params[3];
        if ((current_action == PatchouliJellyfishPrincessPatternA && sequence_index == 3) ||
            current_action == PatchouliJellyfishPrincessPatternB) {
            if (story_target_respawn_ticks > 0)
                --story_target_respawn_ticks;
            if (story_target_respawn_ticks == 0) {
                params[SpawnParamHeading] = 0.0f;
                params[SpawnParamSpeed] = 0.0f;
                params[SpawnParamVariant] = 0.0f;
                story_target_respawn_ticks = -1;
                spawn_owned_object_via_manager(PatchouliObjectJellyfishPrincessChild, position_x,
                                               position_y + 100.0, facing, 1, params, 3);
                play_character_sound(12);
            }
            --story_ring_cooldown_ticks;
            if (story_ring_cooldown_ticks <= 0) {
                play_character_sound(12);
                float const phase = RANDOM_BELOW(360);
                switch (g_battle_difficulty) {
                case DifficultyLunatic:
                    story_ring_cooldown_ticks = 300;
                    for (float n = 0.0f; n < 12.0f; n += 1.0) {
                        params[SpawnParamHeading] = n * 30.0 + phase;
                        params[SpawnParamSpeed] = 6.0f;
                        params[SpawnParamVariant] = 3.0f;
                        spawn_owned_object_via_manager(PatchouliObjectJellyfishPrincessChild,
                                                       position_x, position_y + 100.0, facing, 1,
                                                       params, 3);
                    }
                    break;
                case DifficultyHard:
                    story_ring_cooldown_ticks = 300;
                    for (float n = 0.0f; n < 9.0f; n += 1.0) {
                        params[SpawnParamHeading] = n * 40.0 + phase;
                        params[SpawnParamSpeed] = 6.0f;
                        params[SpawnParamVariant] = 3.0f;
                        spawn_owned_object_via_manager(PatchouliObjectJellyfishPrincessChild,
                                                       position_x, position_y + 100.0, facing, 1,
                                                       params, 3);
                    }
                    break;
                case DifficultyNormal:
                    story_ring_cooldown_ticks = 300;
                    for (float n = 0.0f; n < 8.0f; n += 1.0) {
                        params[SpawnParamHeading] = n * 45.0 + phase;
                        params[SpawnParamSpeed] = 6.0f;
                        params[SpawnParamVariant] = 3.0f;
                        spawn_owned_object_via_manager(PatchouliObjectJellyfishPrincessChild,
                                                       position_x, position_y + 100.0, facing, 1,
                                                       params, 3);
                    }
                    break;
                case DifficultyEasy:
                    story_ring_cooldown_ticks = 360;
                    for (float n = 0.0f; n < 6.0f; n += 1.0) {
                        params[SpawnParamHeading] = n * 60.0 + phase;
                        params[SpawnParamSpeed] = 6.0f;
                        params[SpawnParamVariant] = 3.0f;
                        spawn_owned_object_via_manager(PatchouliObjectJellyfishPrincessChild,
                                                       position_x, position_y + 100.0, facing, 1,
                                                       params, 3);
                    }
                    break;
                }
            }
        }
        if (control_phase == 0 && IDLE_OR_STANDING) {
            set_action(FighterStorySpellDeclare);
            control_phase = 1;
            return;
        }
        if (control_phase == 1 && IDLE_OR_STANDING) {
            face_opponent_and_flip_horizontal_velocity();
            set_action(PatchouliJellyfishPrincessPatternA);
            control_phase = 2;
            return;
        }
        if (control_phase == 2 && current_action == PatchouliJellyfishPrincessPatternA &&
            sequence_index == 3) {
            control_phase = 3;
            control_delay = 60;
            return;
        }
        if (control_phase == 3 && control_delay <= 0) {
            set_action(PatchouliJellyfishPrincessPatternB);
            control_phase = 4;
            return;
        }
        if (control_phase == 4 && current_action == PatchouliJellyfishPrincessPatternA) {
            control_delay = selector_random_roll(30) + 60;
            control_phase = 3;
            return;
        }
        return;
    }
    case StoryNoSpellFirst + DifficultyEasy:
    case StoryNoSpellFirst + DifficultyNormal:
    case StoryNoSpellFirst + DifficultyHard:
    case StoryNoSpellFirst + DifficultyLunatic:
    case StoryNoSpellSecond + DifficultyEasy:
    case StoryNoSpellSecond + DifficultyNormal:
    case StoryNoSpellSecond + DifficultyHard:
    case StoryNoSpellSecond + DifficultyLunatic:
        if (current_action == FighterStoryIdle)
            set_action(FighterStand);
        update_cpu_action_policy();
        return;
    case PatchouliStorySunshineReflector + DifficultyEasy:
    case PatchouliStorySunshineReflector + DifficultyNormal:
    case PatchouliStorySunshineReflector + DifficultyHard:
    case PatchouliStorySunshineReflector + DifficultyLunatic: {
        if (current_action == PatchouliSunshineReflectorPattern && sequence_index == 2) {
            ++story_lattice_tick;
            // Set by identifiers 0 to 3 only; there is no default.
            float threshold, rings, chance;
            switch (g_battle_difficulty) {
            case DifficultyLunatic:
                threshold = 120.0f;
                rings = 4.0f;
                chance = 25.0f;
                break;
            case DifficultyHard:
                threshold = 120.0f;
                rings = 3.0f;
                chance = 15.0f;
                break;
            case DifficultyNormal:
                threshold = 120.0f;
                rings = 2.0f;
                chance = 10.0f;
                break;
            case DifficultyEasy:
                threshold = 180.0f;
                rings = 2.0f;
                chance = 0.0f;
                break;
            }
            if (story_lattice_tick >= threshold && story_lattice_tick % 10 == 0) {
                if (story_lattice_tick == threshold) {
                    story_lattice_ring = 0;
                    saved_x_0 = position_x;
                    anchor_y_1 = position_y + 100.0;
                }
                if (story_lattice_ring < rings) {
                    play_character_sound(61);
                    float const selected = RANDOM_BELOW(6);
                    float params[4];
                    for (float n = 0.0f; n < 6.0f; n += 1.0) {
                        params[SpawnParamHeading] = n * 60.0;
                        params[SpawnParamSpeed] = (story_lattice_ring + 1) * 200.0;
                        params[SpawnParamVariant] = 0.0f;
                        params[SpawnParamSelector3] = 0.0f;
                        if (n == selected)
                            params[SpawnParamSelector3] = 1.0f;
                        float const x =
                            lookup_orientation_cosine_quantized_abs(-params[SpawnParamHeading]) *
                                params[SpawnParamSpeed] +
                            saved_x_0;
                        float const y =
                            lookup_orientation_sine_quantized_abs(-params[SpawnParamHeading]) *
                                params[SpawnParamSpeed] +
                            anchor_y_1;
                        spawn_owned_object_via_manager(PatchouliStoryObjectSunshineReflector, x, y,
                                                       facing, -1, params, 4);
                        if (story_lattice_ring >= 1) {
                            for (float j = 0.0f; j < story_lattice_ring; j += 1.0) {
                                float child[4];
                                child[SpawnParamHeading] = params[SpawnParamHeading] - 120.0;
                                child[SpawnParamRadius1] = (j + 1.0) * 200.0;
                                if (RANDOM_BELOW(100) <= chance)
                                    params[SpawnParamSelector3] = 1.0f;
                                spawn_owned_object_via_manager(
                                    PatchouliStoryObjectSunshineReflector,
                                    lookup_orientation_cosine_quantized_abs(
                                        -child[SpawnParamHeading]) *
                                            child[SpawnParamRadius1] +
                                        x,
                                    lookup_orientation_sine_quantized_abs(
                                        -child[SpawnParamHeading]) *
                                            child[SpawnParamRadius1] +
                                        y,
                                    facing, -1, params, 4);
                            }
                        }
                    }
                    ++story_lattice_ring;
                } else {
                    story_lattice_ring = 0;
                    story_lattice_tick = 0;
                }
            }
        }
        if (control_phase == 0 && IDLE_OR_STANDING) {
            set_action(PatchouliSunshineReflectorPattern);
            control_phase = 1;
            return;
        }
        return;
    }
    }
}
