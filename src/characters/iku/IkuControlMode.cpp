#include "characters/FighterCommandBits.hpp"
#include "battle/BattleState.hpp"
#include "battle/collision/OutcomeRandom.hpp"
#include "engine/AngleLookup.hpp"
#include "battle/spell/Spell.hpp"
#include <deque>
#include <math.h>
#include "characters/RosterFighters.hpp"
#include "characters/iku/IkuActions.hpp"
#include "characters/CpuPolicyMacros.hpp"

using namespace th105;
void Iku::update_control_mode()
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
    case IkuStoryDragonEyes + DifficultyEasy:
    case IkuStoryDragonEyes + DifficultyNormal:
    case IkuStoryDragonEyes + DifficultyHard:
    case IkuStoryDragonEyes + DifficultyLunatic:
        if (control_phase == 0 && IDLE_OR_STANDING) {
            set_action(FighterStorySpellDeclare);
            control_phase = 1;
            return;
        }
        if (control_phase == 1 && IDLE_OR_STANDING) {
            face_opponent_and_flip_horizontal_velocity();
            set_action(IkuDragonEyesPattern);
            control_phase = 2;
            return;
        }
        if (control_phase == 2 && IDLE_OR_STANDING) {
            if (position_x <= 640.0f) {
                policy_x = RANDOM_BELOW(8) * static_cast<float>(facing);
                policy_y = static_cast<float>(RANDOM_BELOW(4)) + 8.0;
            } else {
                policy_x = -static_cast<float>(RANDOM_BELOW(8)) * facing;
                policy_y = static_cast<float>(RANDOM_BELOW(4)) + 8.0;
            }
            policy_scale = 0.25f;
            set_action(FighterStoryJump);
            control_phase = 1;
            return;
        }
        return;
    case IkuStoryKaminariHome + DifficultyEasy:
    case IkuStoryKaminariHome + DifficultyNormal:
    case IkuStoryKaminariHome + DifficultyHard:
    case IkuStoryKaminariHome + DifficultyLunatic:
        if (control_phase == 0 && IDLE_OR_STANDING) {
            set_action(FighterStorySpellDeclare);
            control_phase = 1;
            return;
        }
        if (control_phase == 1 && IDLE_OR_STANDING) {
            face_opponent_and_flip_horizontal_velocity();
            control_step = selector_random_roll(3);
            if (g_battle_difficulty == DifficultyEasy || g_battle_difficulty == DifficultyNormal)
                control_step = 0;
            if (control_step == 0) {
                policy_x = 2.0 - static_cast<float>(RANDOM_BELOW(8));
                policy_y = static_cast<float>(RANDOM_BELOW(4)) + 8.0;
                policy_scale = 0.25f;
                set_action(FighterStoryJump);
                control_phase = 2;
                return;
            }
            if (control_step == 1) {
                float const vy = static_cast<float>(RANDOM_BELOW(4)) + 8.0;
                policy_y = vy;
                policy_scale = 0.25f;
                float const delta = attack_state.opponent->position_x - position_x;
                float const distance = fabs(static_cast<double>(delta));
                policy_x = distance / ((vy * 2) * 4.0);
                policy_x = (static_cast<unsigned>(selector_random_roll(6) - 3)) + policy_x;
                if (policy_x >= 10.0f)
                    policy_x = 10.0f;
                if (policy_x <= -10.0f)
                    policy_x = -10.0f;
                set_action(FighterStoryJump);
                control_phase = 2;
                return;
            }
            if (control_step == 2) {
                if (position_x <= 640.0f) {
                    policy_x = RANDOM_BELOW(8) * static_cast<float>(facing);
                    policy_y = static_cast<float>(RANDOM_BELOW(4)) + 8.0;
                } else {
                    policy_x = -static_cast<float>(RANDOM_BELOW(8)) * facing;
                    policy_y = static_cast<float>(RANDOM_BELOW(4)) + 8.0;
                }
                policy_scale = 0.25f;
                set_action(FighterStoryJump);
                control_phase = 2;
                return;
            }
        }
        if (control_phase == 2 && IDLE_OR_STANDING) {
            set_action(IkuKaminariHomePattern);
            control_phase = 1;
        }
        return;
    case IkuStoryThunderThornfish + DifficultyEasy:
    case IkuStoryThunderThornfish + DifficultyNormal:
    case IkuStoryThunderThornfish + DifficultyHard:
    case IkuStoryThunderThornfish + DifficultyLunatic:
        if (control_phase == 0 && IDLE_OR_STANDING) {
            set_action(FighterStorySpellDeclare);
            control_phase = 1;
            return;
        }
        if (control_phase == 1 && IDLE_OR_STANDING)
            set_action(IkuThunderThornfishPattern);
        return;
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
    case IkuStoryThunderGarden + DifficultyEasy:
    case IkuStoryThunderGarden + DifficultyNormal:
    case IkuStoryThunderGarden + DifficultyHard:
    case IkuStoryThunderGarden + DifficultyLunatic: {
        if (control_phase == 0) {
            if (IDLE_OR_STANDING) {
                control_phase = 1;
                set_action(IkuThunderGardenPattern);
                return;
            }
            melee_invulnerable_time = 2;
            bullet_invulnerable_time = 2;
        }
        if (control_phase != 1)
            return;
        // The switch sets these only for identifiers 0 to 3.
        int period, burst_period;
        float count;
        switch (g_battle_difficulty) {
        case DifficultyLunatic:
            count = 12.0f;
            burst_period = 120;
            period = 240;
            break;
        case DifficultyHard:
            count = 12.0f;
            burst_period = 130;
            period = 300;
            break;
        case DifficultyNormal:
            count = 10.0f;
            burst_period = 140;
            period = 300;
            break;
        case DifficultyEasy:
            count = 10.0f;
            burst_period = 150;
            period = 300;
            break;
        }
        ++story_storm_tick;
        float params[3];
        if (story_storm_tick % period == 0 && g_battle_difficulty != DifficultyEasy) {
            play_character_sound(0);
            float const phase = RANDOM_BELOW(30);
            for (float n = 0.0f; n < count; n += 1.0) {
                params[SpawnParamHeading] = n * (360.0 / count) + phase;
                params[SpawnParamSpeed] = 4.0f;
                params[SpawnParamVariant] = 0.0f;
                spawn_owned_object_via_manager(IkuStoryObjectThunderGarden, position_x,
                                               position_y + 100.0, facing, 1, params, 3);
            }
            if (g_battle_difficulty == DifficultyLunatic) {
                for (float n = 0.0f; n < count; n += 1.0) {
                    params[SpawnParamHeading] = n * (360.0 / count) + phase + 180.0 / count;
                    params[SpawnParamSpeed] = 6.0f;
                    params[SpawnParamVariant] = 0.0f;
                    spawn_owned_object_via_manager(IkuStoryObjectThunderGarden, position_x,
                                                   position_y + 100.0, facing, 1, params, 3);
                }
            }
        }
        if (story_storm_tick % burst_period == 60) {
            params[SpawnParamHeading] = 0.0f;
            params[SpawnParamSpeed] = 0.0f;
            params[SpawnParamVariant] = 4.0f;
            storm_burst_next_shot = 1;
            storm_burst_tick = 0;
            spawn_owned_object_via_manager(IkuStoryObjectThunderGarden, position_x,
                                           position_y + 100.0, facing, 1, params, 3);
        }
        if (storm_burst_next_shot > 0) {
            float limit;
            switch (g_battle_difficulty) {
            case DifficultyLunatic:
                limit = 8.0f;
                break;
            case DifficultyHard:
                limit = 7.0f;
                break;
            case DifficultyNormal:
                limit = 6.0f;
                break;
            case DifficultyEasy:
                limit = 4.0f;
                break;
            }
            if (storm_burst_tick % 4 == 0) {
                params[SpawnParamHeading] = RANDOM_BELOW(360);
                params[SpawnParamSpeed] = static_cast<float>(RANDOM_BELOW(480)) + 20.0;
                params[SpawnParamVariant] = 2.0f;
                spawn_owned_object_via_manager(
                    IkuStoryObjectThunderGarden,
                    lookup_orientation_cosine_quantized_abs(-params[SpawnParamHeading]) *
                            params[SpawnParamSpeed] * facing +
                        position_x,
                    lookup_orientation_cosine_quantized_abs(-params[SpawnParamHeading]) *
                            params[SpawnParamSpeed] +
                        position_y + 100.0,
                    facing, 1, params, 3);
                ++storm_burst_next_shot;
            }
            if ((storm_burst_next_shot - 1) > limit)
                storm_burst_next_shot = 0;
            ++storm_burst_tick;
        }
        return;
    }
    }
}
