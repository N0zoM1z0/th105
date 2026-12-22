#include "characters/FighterCommandBits.hpp"
#include <stddef.h>
#include "battle/collision/Collision.hpp"
#include "battle/spell/SpellRuntime.hpp"
#include "characters/RosterFighters.hpp"
#include "characters/remilia/RemiliaActions.hpp"

using namespace th105;

namespace th105 {

int __cdecl selector_random_roll(int limit);

} // namespace th105

void Remilia::update_control_mode()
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

    if (current_action > FighterLastBeforeHitReaction && current_action < FighterStandingGuardFirst) {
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
        const short record_id = (&hand[0])->record_id;
        switch (record_id) {
        case RemiliaStoryMiserableFate + DifficultyEasy: case RemiliaStoryMiserableFate + DifficultyNormal:
        case RemiliaStoryMiserableFate + DifficultyHard: case RemiliaStoryMiserableFate + DifficultyLunatic:
            if (control_phase == 0) {
                if (current_action == FighterStoryIdle || current_action == FighterStand) {
                    set_action(FighterStorySpellDeclare);
                    control_phase = 1;
                    break;
                }
            }
            if (control_phase == 1 && attack_state.opponent->attack_state.health > 0) {
                if (current_action == FighterStoryIdle || current_action == FighterStand) {
                    face_opponent_and_flip_horizontal_velocity();
                    policy_x = static_cast<float>(
                        15.0 - static_cast<float>(
                            static_cast<unsigned int>(selector_random_roll(30))));
                    policy_y = static_cast<float>(
                        static_cast<float>(
                            static_cast<unsigned int>(selector_random_roll(4))) + 15.0);
                    policy_scale = 0.75f;
                    set_action(FighterStoryJump);
                    control_phase = 2;
                    break;
                }
            }
            if (control_phase == 2) {
                if (attack_state.opponent->attack_state.health <= 0) {
                    control_phase = 1;
                    break;
                }
                if (current_action == FighterStoryIdle || current_action == FighterStand) {
                    face_opponent_and_flip_horizontal_velocity();
                    set_action(RemiliaMiserableFatePattern);
                    control_phase = 1;
                }
            }
            break;

        case RemiliaStoryBombardNight + DifficultyEasy: case RemiliaStoryBombardNight + DifficultyNormal:
        case RemiliaStoryBombardNight + DifficultyHard: case RemiliaStoryBombardNight + DifficultyLunatic:
            if (control_phase == 0) {
                if (current_action == FighterStoryIdle || current_action == FighterStand) {
                    set_action(FighterStorySpellDeclare);
                    control_phase = 1;
                    break;
                }
            }
            if (control_phase == 1) {
                if (current_action == FighterStoryIdle || current_action == FighterStand) {
                    face_opponent_and_flip_horizontal_velocity();
                    set_action(RemiliaBombardNightPatternA);
                    control_phase = 3;
                    break;
                }
            }
            if (control_phase == 2 && attack_state.opponent->attack_state.health > 0) {
                if (current_action == FighterStoryIdle || current_action == FighterStand) {
                    face_opponent_and_flip_horizontal_velocity();
                    policy_x = static_cast<float>(
                        15.0 - static_cast<float>(
                            static_cast<unsigned int>(selector_random_roll(30))));
                    policy_y = static_cast<float>(
                        static_cast<float>(
                            static_cast<unsigned int>(selector_random_roll(4))) + 15.0);
                    policy_scale = 0.75f;
                    set_action(FighterStoryJump);
                    control_phase = 3;
                    break;
                }
            }
            if (control_phase == 3) {
                if (current_action == FighterStoryIdle || current_action == FighterStand) {
                    face_opponent_and_flip_horizontal_velocity();
                    set_action(RemiliaBombardNightPatternB);
                    control_phase = 1;
                }
            }
            break;

        case RemiliaStoryVampireSwoop + DifficultyEasy: case RemiliaStoryVampireSwoop + DifficultyNormal:
        case RemiliaStoryVampireSwoop + DifficultyHard: case RemiliaStoryVampireSwoop + DifficultyLunatic:
            if (control_phase == 0) {
                if (current_action == FighterStoryIdle || current_action == FighterStand) {
                    set_action(FighterStorySpellDeclare);
                    control_phase = 1;
                    break;
                }
            }
            if (control_phase == 1) {
                face_opponent_and_flip_horizontal_velocity();
                if (current_action == FighterStoryIdle || current_action == FighterStand) {
                    control_phase = 1;
                    if (static_cast<unsigned int>(selector_random_roll(100)) <= 50)
                        set_action(RemiliaVampireSwoopPatternB);
                    else
                        set_action(RemiliaVampireSwoopPatternA);
                }
            }
            break;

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
            break;

        case RemiliaStoryRemiliaStalker + DifficultyEasy: case RemiliaStoryRemiliaStalker + DifficultyNormal:
        case RemiliaStoryRemiliaStalker + DifficultyHard: case RemiliaStoryRemiliaStalker + DifficultyLunatic:
            if (control_phase == 0 &&
                (current_action == FighterStoryIdle || current_action == FighterStand)) {
                set_action(RemiliaRemiliaStalkerPattern);
                control_phase = 1;
            }
            break;

        default:
            break;
        }
    }
}
