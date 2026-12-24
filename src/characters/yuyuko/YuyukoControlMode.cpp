#include "characters/FighterCommandBits.hpp"
#include "battle/BattleState.hpp"
#include "battle/collision/OutcomeRandom.hpp"
#include "battle/spell/Spell.hpp"
#include <deque>
#include "characters/RosterFighters.hpp"
#include "characters/yuyuko/YuyukoActions.hpp"
#include "characters/CpuPolicyMacros.hpp"

using namespace th105;
void Yuyuko::update_control_mode()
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
    case YuyukoStoryMeikaiMysterySpot + DifficultyEasy:
    case YuyukoStoryMeikaiMysterySpot + DifficultyNormal:
    case YuyukoStoryMeikaiMysterySpot + DifficultyHard:
    case YuyukoStoryMeikaiMysterySpot + DifficultyLunatic:
        if (control_phase == 0 && IDLE_OR_STANDING) {
            set_action(FighterStorySpellDeclare);
            control_phase = 1;
            return;
        }
        if (control_phase == 1 && attack_state.opponent->attack_state.health > 0 &&
            IDLE_OR_STANDING) {
            face_opponent_and_flip_horizontal_velocity();
            if (position_x < 320.0f) {
                if (facing == 1) {
                    policy_x = static_cast<float>(RANDOM_BELOW(5)) + 5.0;
                    policy_y = static_cast<float>(RANDOM_BELOW(4)) + 12.0;
                } else {
                    policy_x = -5.0 - static_cast<float>(RANDOM_BELOW(5));
                    policy_y = static_cast<float>(RANDOM_BELOW(4)) + 12.0;
                }
            } else if (position_x > 960.0) {
                if (facing == 1) {
                    policy_x = -5.0 - static_cast<float>(RANDOM_BELOW(5));
                    policy_y = static_cast<float>(RANDOM_BELOW(4)) + 12.0;
                } else {
                    policy_x = static_cast<float>(RANDOM_BELOW(5)) + 5.0;
                    policy_y = static_cast<float>(RANDOM_BELOW(4)) + 12.0;
                }
            } else {
                policy_x = 5.0 - static_cast<float>(RANDOM_BELOW(10));
                policy_y = static_cast<float>(RANDOM_BELOW(4)) + 10.0;
                policy_scale = 0.3f;
                set_action(FighterStoryJump);
                control_phase = 2;
                return;
            }
            policy_scale = 0.3f;
            set_action(FighterStoryJump);
            control_phase = 2;
        }
        if (control_phase == 2) {
            if (attack_state.opponent->attack_state.health > 0) {
                if (IDLE_OR_STANDING) {
                    face_opponent_and_flip_horizontal_velocity();
                    set_action(YuyukoMeikaiMysterySpotPattern);
                    control_phase = 1;
                    return;
                }
            } else
                control_phase = 1;
        }
        return;
    case YuyukoStoryChouNoHane + DifficultyEasy:
    case YuyukoStoryChouNoHane + DifficultyNormal:
    case YuyukoStoryChouNoHane + DifficultyHard:
    case YuyukoStoryChouNoHane + DifficultyLunatic:
        if (control_phase == 0 && IDLE_OR_STANDING) {
            set_action(FighterStorySpellDeclare);
            control_phase = 1;
            return;
        }
        if (control_phase == 1 && IDLE_OR_STANDING) {
            set_action(YuyukoChouNoHanePatternA);
            control_phase = 2;
            return;
        }
        if (control_phase == 2 && attack_state.opponent->attack_state.health > 0 &&
            IDLE_OR_STANDING) {
            face_opponent_and_flip_horizontal_velocity();
            if (position_x < 320.0f) {
                if (facing == 1) {
                    set_action(YuyukoChouNoHanePatternB);
                    control_phase = 1;
                    return;
                } else {
                    set_action(YuyukoChouNoHanePatternC);
                    control_phase = 1;
                    return;
                }
            } else if (position_x > 960.0) {
                if (facing == 1) {
                    set_action(YuyukoChouNoHanePatternC);
                    control_phase = 1;
                    return;
                } else {
                    set_action(YuyukoChouNoHanePatternB);
                    control_phase = 1;
                    return;
                }
            } else {
                if (RANDOM_BELOW(100) <= 50) {
                    set_action(YuyukoChouNoHanePatternB);
                    control_phase = 1;
                    return;
                } else {
                    set_action(YuyukoChouNoHanePatternC);
                    control_phase = 1;
                    return;
                }
            }
        }
        return;
    case YuyukoStoryShishiteDaidanen + DifficultyEasy:
    case YuyukoStoryShishiteDaidanen + DifficultyNormal:
    case YuyukoStoryShishiteDaidanen + DifficultyHard:
    case YuyukoStoryShishiteDaidanen + DifficultyLunatic:
        if (control_phase == 0 && IDLE_OR_STANDING) {
            set_action(ENTER_STORY_HOVER);
            control_phase = 1;
            return;
        }
        if (current_action == STORY_HOVER && sequence_index == STORY_HOVER_BARRAGE) {
            --spiral_wave_ticks;
            --unread_spiral_countdown;
            if (spiral_wave_ticks <= 0) {
                float wave_limit;
                switch (g_battle_difficulty) {
                case DifficultyLunatic:
                    wave_limit = 6.0f;
                    break;
                case DifficultyHard:
                    wave_limit = 4.0f;
                    break;
                case DifficultyNormal:
                    wave_limit = 3.0f;
                    break;
                case DifficultyEasy:
                    wave_limit = 1.0f;
                    break;
                }
                if (spiral_wave_ticks % 30 == 0) {
                    if (wave_limit > spiral_waves_emitted) {
                        float const center_x = static_cast<float>(RANDOM_BELOW(800)) + 240.0;
                        float const center_y = static_cast<float>(RANDOM_BELOW(400)) + 100.0;
                        float params[3];
                        params[SpawnParamRadius1] = static_cast<float>(RANDOM_BELOW(100)) + 650.0;
                        for (float index = 0.0f; index < 12.0f; index += 1.0) {
                            params[SpawnParamHeading] = index * 30.0;
                            params[SpawnParamVariant] = 0.0f;
                            spawn_owned_object_via_manager(STORY_SPIRAL_EMITTER, center_x, center_y,
                                                           facing, 1, params, 3);
                        }
                        ++spiral_waves_emitted;
                        play_character_sound(13);
                        return;
                    } else {
                        spiral_waves_emitted = 0;
                        spiral_wave_ticks = 180;
                        return;
                    }
                }
            }
        }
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
    }
}
