#include "characters/FighterCommandBits.hpp"
#include <stddef.h>
#include "battle/collision/Collision.hpp"
#include "battle/spell/Spell.hpp"
#include "characters/RosterFighters.hpp"
#include "characters/komachi/KomachiActions.hpp"
#include "battle/collision/OutcomeRandom.hpp"

using namespace th105;

void Komachi::update_control_mode()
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

    if (hand_count >= 1) {
        const short record_id = hand[0].record_id;
        switch (record_id) {
        case KomachiStoryAwakenedJibakurei + DifficultyEasy:
        case KomachiStoryAwakenedJibakurei + DifficultyNormal:
        case KomachiStoryAwakenedJibakurei + DifficultyHard:
        case KomachiStoryAwakenedJibakurei + DifficultyLunatic:
            if (control_phase == 0) {
                if (current_action == FighterStoryIdle || current_action == FighterStand) {
                    set_action(FighterStorySpellDeclare);
                    control_phase = 1;
                    return;
                }
            }
            if (control_phase == 1 && attack_state.opponent->attack_state.health > 0) {
                if (current_action == FighterStoryIdle || current_action == FighterStand) {
                    set_action(KomachiAwakenedJibakureiPatternA);
                    control_phase = 2;
                    return;
                }
            }
            if (control_phase == 2 && attack_state.opponent->attack_state.health > 0) {
                if (current_action == FighterStoryIdle || current_action == FighterStand) {
                    set_action(KomachiAwakenedJibakureiPatternB);
                    control_phase = 3;
                    return;
                }
            }
            if (control_phase == 3) {
                if (attack_state.opponent->attack_state.health > 0 &&
                    (current_action == FighterStoryIdle || current_action == FighterStand)) {
                    face_opponent_and_flip_horizontal_velocity();
                    if (facing == 1) {
                        if (position_x < 180.0f) {
                            set_action(FighterStoryWalkForward);
                            motion_x = 5.0f;
                            control_delay = selector_random_roll(30) + 60;
                            return;
                        }
                        if (static_cast<unsigned int>(selector_random_roll(100)) > 50) {
                            set_action(FighterStoryWalkForward);
                            motion_x = 4.0f;
                            control_delay = selector_random_roll(60) + 30;
                            return;
                        } else {
                            set_action(FighterStoryWalkBackward);
                            motion_y = -4.0f;
                            control_delay = selector_random_roll(60) + 30;
                            return;
                        }
                    } else {
                        if (position_x > 1100.0f) {
                            set_action(FighterStoryWalkForward);
                            motion_x = 5.0f;
                            control_delay = selector_random_roll(30) + 60;
                            return;
                        }
                        if (static_cast<unsigned int>(selector_random_roll(100)) > 50) {
                            set_action(FighterStoryWalkForward);
                            motion_x = 4.0f;
                            control_delay = selector_random_roll(60) + 30;
                            return;
                        } else {
                            set_action(FighterStoryWalkBackward);
                            motion_y = -4.0f;
                            control_delay = selector_random_roll(60) + 30;
                            return;
                        }
                    }
                }
                if ((current_action == FighterStoryWalkForward ||
                     current_action == FighterStoryWalkBackward) &&
                    control_delay <= 0) {
                    control_phase = 1;
                    set_action(FighterStoryIdle);
                }
            }
            return;

        case KomachiStorySenbetsuScythe + DifficultyEasy:
        case KomachiStorySenbetsuScythe + DifficultyNormal:
        case KomachiStorySenbetsuScythe + DifficultyHard:
        case KomachiStorySenbetsuScythe + DifficultyLunatic:
            if (control_phase == 0) {
                if (current_action == FighterStoryIdle || current_action == FighterStand) {
                    set_action(FighterStorySpellDeclare);
                    control_phase = 1;
                    return;
                }
            }
            if (control_phase == 1 && attack_state.opponent->attack_state.health > 0) {
                if (current_action == FighterStoryIdle || current_action == FighterStand) {
                    face_opponent_and_flip_horizontal_velocity();
                    policy_x = 10.0 - static_cast<float>(
                                          static_cast<unsigned int>(selector_random_roll(20)));
                    policy_y = (static_cast<unsigned int>(selector_random_roll(4))) + 10.0f;
                    policy_scale = 0.5f;
                    set_action(FighterStoryJump);
                    control_phase = 2;
                    return;
                }
            }
            if (control_phase == 2 && attack_state.opponent->attack_state.health > 0) {
                if (current_action == FighterStoryIdle || current_action == FighterStand) {
                    face_opponent_and_flip_horizontal_velocity();
                    set_action(KomachiSenbetsuScythePattern);
                    control_phase = 1;
                }
            }
            return;

        case KomachiStorySoulGame + DifficultyEasy:
        case KomachiStorySoulGame + DifficultyNormal:
        case KomachiStorySoulGame + DifficultyHard:
        case KomachiStorySoulGame + DifficultyLunatic:
            if (control_phase == 0) {
                if (current_action == FighterStoryIdle || current_action == FighterStand) {
                    set_action(FighterStorySpellDeclare);
                    control_phase = 1;
                    return;
                }
            }
            if (control_phase == 1 && attack_state.opponent->attack_state.health > 0) {
                if (current_action == FighterStoryIdle || current_action == FighterStand) {
                    set_action(KomachiSoulGamePatternA);
                    control_phase = 2;
                    return;
                }
            }
            if (control_phase == 2) {
                if (attack_state.opponent->attack_state.health > 0 &&
                    (current_action == FighterStoryIdle || current_action == FighterStand)) {
                    face_opponent_and_flip_horizontal_velocity();
                    if (static_cast<unsigned int>(selector_random_roll(100)) < 50) {
                        control_phase = 1;
                        set_action(KomachiSoulGamePatternB);
                    } else if (facing == 1) {
                        if (position_x < 180.0f) {
                            set_action(FighterStoryWalkForward);
                            motion_x = 5.0f;
                            control_delay = selector_random_roll(30) + 60;
                            return;
                        }
                        if (static_cast<unsigned int>(selector_random_roll(100)) > 50) {
                            set_action(FighterStoryWalkForward);
                            motion_x = 4.0f;
                            control_delay = selector_random_roll(60) + 30;
                            return;
                        } else {
                            set_action(FighterStoryWalkBackward);
                            motion_y = -4.0f;
                            control_delay = selector_random_roll(60) + 30;
                            return;
                        }
                    } else if (position_x > 1100.0f) {
                        set_action(FighterStoryWalkForward);
                        motion_x = 5.0f;
                        control_delay = selector_random_roll(30) + 60;
                        return;
                    } else {
                        if (static_cast<unsigned int>(selector_random_roll(100)) > 50) {
                            set_action(FighterStoryWalkForward);
                            motion_x = 4.0f;
                            control_delay = selector_random_roll(60) + 30;
                            return;
                        } else {
                            set_action(FighterStoryWalkBackward);
                            motion_y = -4.0f;
                            control_delay = selector_random_roll(60) + 30;
                            return;
                        }
                    }
                }
                if ((current_action == FighterStoryWalkForward ||
                     current_action == FighterStoryWalkBackward) &&
                    control_delay <= 0) {
                    control_phase = 1;
                    set_action(FighterStoryIdle);
                }
            }
            return;

        case FighterStoryUnusedSpell4Record + DifficultyEasy:
        case FighterStoryUnusedSpell4Record + DifficultyNormal:
        case FighterStoryUnusedSpell4Record + DifficultyHard:
        case FighterStoryUnusedSpell4Record + DifficultyLunatic:
            if (control_phase == 0) {
                if (current_action == FighterStoryIdle || current_action == FighterStand) {
                    set_action(FighterStorySpellDeclare);
                    control_phase = 1;
                    return;
                }
            }
            if (control_phase == 1 &&
                (current_action == FighterStoryIdle || current_action == FighterStand)) {
                control_phase = 2;
                set_action(FighterStoryUnusedSpell4Pattern);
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

        case FighterStoryUnusedSpell5Record + DifficultyEasy:
        case FighterStoryUnusedSpell5Record + DifficultyNormal:
        case FighterStoryUnusedSpell5Record + DifficultyHard:
        case FighterStoryUnusedSpell5Record + DifficultyLunatic:
            if (current_action != FighterStoryUnusedSpell5Pattern)
                secondary_command_flags = FighterStoryUnusedSpell5Pattern;
            return;
        }
    }
}
