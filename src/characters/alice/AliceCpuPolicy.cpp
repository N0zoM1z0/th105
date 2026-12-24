#include "battle/collision/OutcomeRandom.hpp"
#include "engine/AngleAtan2.hpp"
#include "engine/Mt19937.hpp"
#include "battle/collision/CollisionResults.hpp"
#include "characters/CpuInputPlan.hpp"
#include "characters/FighterCommandBits.hpp"
#include "battle/spell/Spell.hpp"
#include <deque>
// 0x004F4B80: picks the computer player's next command.
#include <stdlib.h>
#include "characters/RosterFighters.hpp"
#include "characters/alice/AliceActions.hpp"
// The policy leaves through its shared dispatch label.
#define INPUT_DONE            \
    {                         \
        input_bc = 2;         \
        goto policy_dispatch; \
    }
#include "characters/CpuPolicyMacros.hpp"

using namespace th105;

void Alice::update_cpu_action_policy()
{
    primary_command_flags = 0;
    secondary_command_flags = 0;
    float const distance_x = abs(attack_state.opponent->position_x - position_x);
    int const dy = attack_state.opponent->position_y - position_y;
    --control_delay;
    float const distance_y = abs(dy);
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
        if (mt19937_next_u32() % 100 <= 10) {
            input_a = 1;
            input_horizontal = selector_random_roll(3) - 1;
        }
    }
    if (current_action <= FighterGuardOrRecoveryEnd - 1) {
        control_step = 0;
        cpu_combo_roll = 0;
    }
    control_count = selector_random_roll(1000);
    if (attack_state.opponent->attack_state.health <= 0)
        return;
// The action-stage windows and sequence choices are Alice's own.
#define ROLL_CPU_COMBO_200()                                                                   \
    if (attack_state.collision_result == 0)                                                    \
        cpu_combo_roll = 0;                                                                    \
    else if (attack_state.collision_result != CollisionReversalContact && cpu_combo_roll == 0) \
    cpu_combo_roll = selector_random_roll(200)
#define ROLL_CPU_COMBO_WITH_DELAY()                                                              \
    if (attack_state.collision_result == 0)                                                      \
        cpu_combo_roll = 0;                                                                      \
    else if (attack_state.collision_result != CollisionReversalContact && cpu_combo_roll == 0) { \
        cpu_combo_roll = selector_random_roll(100);                                              \
        control_phase = selector_random_roll(30);                                                \
        control_step = 0;                                                                        \
    }                                                                                            \
    if (attack_state.collision_result == CollisionHitConfirm)                                    \
        ++control_step;                                                                          \
    if (control_step < control_phase)                                                            \
    break
#define ALICE_SEQUENCE_SWITCH()        \
    switch (hand[0].record_id) {       \
    case AliceCardArtfulSacrifice:     \
        input_bc = 2;                  \
        break;                         \
    case AliceCardLittleLegion:        \
        input_bc = 2;                  \
        break;                         \
    case AliceCardShanghaiDoll:        \
        input_bc = 2;                  \
        break;                         \
    case AliceCardReturnInanimateness: \
        input_bc = 2;                  \
        break;                         \
    case AliceCardDollsWar:            \
        if (distance_x < 540.0f)       \
            input_bc = 2;              \
        break;                         \
    case AliceCardHouraiDoll:          \
        input_bc = 2;                  \
        break;                         \
    case AliceCardSeekerDolls:         \
        if (distance_x > 320.0f)       \
            input_bc = 2;              \
        break;                         \
    }
    switch (current_action) {
    case FighterGroundDashForward:
        if (cpu_combo_roll == 0) {
            cpu_combo_roll = 100;
            if (distance_x >= 700.0f)
                cpu_combo_roll = selector_random_roll(100) + 1;
        }
        if ((position_x > attack_state.opponent->position_x && facing == -1) ||
            (position_x < attack_state.opponent->position_x && facing == 1)) {
            if (cpu_combo_roll < 50)
                break;
            if (distance_x < 220.0 && RANDOM_BELOW(1000) < 100 && distance_y < 50.0) {
                input_horizontal = facing;
                input_a = 2;
            } else if (distance_x >= 400.0 && distance_x <= 600.0f && distance_y < 80.0f &&
                       RANDOM_BELOW(1000) < 50) {
                input_horizontal = facing;
                input_b = 2;
            } else if (distance_x >= 500.0 && distance_x <= 650.0f && distance_y == 0.0f &&
                       RANDOM_BELOW(1000) < 30) {
                input_horizontal = facing;
                input_c = 2;
            }
        }
        break;
    case FighterAttackA:
        ROLL_COMBO();
        if (COMBO_ROLL_IN(10, 90))
            PRESS_AND_BREAK(input_a, 0, 0)
        break;
    case FighterAttackFarA:
        ROLL_CPU_COMBO_200();
        if (COMBO_ROLL_IN(30, 45))
            PRESS_AND_BREAK(input_a, facing, 0)
        if (COMBO_ROLL_IN(45, 55) && spirit >= 400)
            PRESS_AND_BREAK(input_b, 0, 0)
        if (COMBO_ROLL_IN(55, 65) && spirit >= 400)
            PRESS_AND_BREAK(input_b, facing, 0)
        if (COMBO_ROLL_IN(65, 75) && spirit >= 400 && attack_state.opponent->position_y == 0.0f)
            PRESS_AND_BREAK(input_b, 0, 1)
        if (COMBO_ROLL_IN(75, 80) && spirit >= 600)
            PRESS_AND_BREAK(input_b, 0, 0)
        if (COMBO_ROLL_IN(80, 85) && spirit >= 600)
            PRESS_AND_BREAK(input_b, facing, 0)
        if (COMBO_ROLL_IN(85, 90) && spirit >= 600)
            PRESS_AND_BREAK(input_b, 0, 1)
        break;
    case FighterAttack6A:
        ROLL_COMBO();
        if (COMBO_ROLL_IN(45, 55) && spirit >= 400)
            PRESS_AND_BREAK(input_b, 0, 0)
        if (COMBO_ROLL_IN(55, 65) && spirit >= 400)
            PRESS_AND_BREAK(input_b, facing, 0)
        if (COMBO_ROLL_IN(65, 75) && spirit >= 400 && attack_state.opponent->position_y == 0.0f)
            PRESS_AND_BREAK(input_b, 0, 1)
        if (COMBO_ROLL_IN(75, 80) && spirit >= 600)
            PRESS_AND_BREAK(input_c, 0, 0)
        if (COMBO_ROLL_IN(80, 85) && spirit >= 600)
            PRESS_AND_BREAK(input_b, facing, 0)
        if (COMBO_ROLL_IN(85, 90) && spirit >= 600)
            PRESS_AND_BREAK(input_c, 0, 1)
        if (COMBO_ROLL_IN(0, 5) && spirit >= 400) {
            secondary_command_flags = COMMAND_236_B;
            break;
        }
        if (COMBO_ROLL_IN(5, 10) && spirit >= 400) {
            secondary_command_flags = COMMAND_236_C;
            break;
        }
        if (COMBO_ROLL_IN(10, 15) && spirit >= 400) {
            secondary_command_flags = COMMAND_623_B;
            break;
        }
        if (COMBO_ROLL_IN(15, 20) && spirit >= 400 &&
            attack_state.collision_result != CollisionHitConfirm) {
            secondary_command_flags = COMMAND_214_B;
            break;
        }
        if (COMBO_ROLL_IN(20, 25) && spirit >= 400 &&
            attack_state.collision_result != CollisionHitConfirm) {
            secondary_command_flags = COMMAND_214_C;
            break;
        }
        if (COMBO_ROLL_IN(95, 100) && hand_count > 0) {
            switch (hand[0].record_id) {
            case AliceCardArtfulSacrifice:
                if (attack_state.collision_result != CollisionHitConfirm)
                    input_bc = 2;
                break;
            case AliceCardLittleLegion:
                input_bc = 2;
                break;
            case AliceCardShanghaiDoll:
                input_bc = 2;
                break;
            case AliceCardReturnInanimateness:
                input_bc = 2;
                break;
            case AliceCardDollsWar:
                input_bc = 2;
                break;
            case AliceCardHouraiDoll:
                input_bc = 2;
                break;
            }
        }
        break;
    case FighterAttack2A:
        ROLL_COMBO();
        if (COMBO_ROLL_IN(40, 50) && distance_x > 250.0)
            PRESS_AND_BREAK(input_a, facing, 0)
        if (COMBO_ROLL_IN(50, 55) && distance_x > 100.0) {
            input_a = 2;
            input_horizontal = facing;
            input_vertical = 1;
            break;
        }
        if (COMBO_ROLL_IN(55, 65) && spirit >= 400)
            PRESS_AND_BREAK(input_b, 0, 0)
        if (COMBO_ROLL_IN(65, 75) && spirit >= 400)
            PRESS_AND_BREAK(input_a, 0, 1)
        break;
    case FighterAttack3A:
        ROLL_CPU_COMBO_200();
        if (COMBO_ROLL_IN(45, 65) && spirit >= 400)
            PRESS_AND_BREAK(input_b, 0, 0)
        if (COMBO_ROLL_IN(65, 70) && spirit >= 400 && attack_state.opponent->position_y == 0.0f)
            PRESS_AND_BREAK(input_b, 0, 1)
        if (COMBO_ROLL_IN(75, 80) && spirit >= 600)
            PRESS_AND_BREAK(input_b, 0, 0)
        if (COMBO_ROLL_IN(80, 85) && spirit >= 600)
            PRESS_AND_BREAK(input_b, facing, 0)
        if (COMBO_ROLL_IN(85, 90) && spirit >= 600)
            PRESS_AND_BREAK(input_b, 0, 1)
        if (COMBO_ROLL_IN(0, 5) && spirit >= 400) {
            secondary_command_flags = COMMAND_236_B;
            break;
        }
        if (COMBO_ROLL_IN(5, 10) && spirit >= 400) {
            secondary_command_flags = COMMAND_236_C;
            break;
        }
        if (COMBO_ROLL_IN(10, 15) && spirit >= 400) {
            secondary_command_flags = COMMAND_623_B;
            break;
        }
        if (COMBO_ROLL_IN(15, 20) && spirit >= 400 &&
            attack_state.collision_result != CollisionHitConfirm) {
            secondary_command_flags = COMMAND_214_B;
            break;
        }
        if (COMBO_ROLL_IN(20, 25) && spirit >= 400 &&
            attack_state.collision_result != CollisionHitConfirm) {
            secondary_command_flags = COMMAND_214_C;
            break;
        }
        if (COMBO_ROLL_IN(95, 100) && hand_count > 0) {
            switch (hand[0].record_id) {
            case AliceCardArtfulSacrifice:
                if (attack_state.collision_result != CollisionHitConfirm)
                    input_bc = 2;
                break;
            case AliceCardReturnInanimateness:
                if (attack_state.collision_result != CollisionHitConfirm)
                    input_bc = 2;
                break;
            case AliceCardLittleLegion:
                input_bc = 2;
                break;
            case AliceCardDollsWar:
                input_bc = 2;
                break;
            }
        }
        break;
    case FighterDashAttackA:
        ROLL_COMBO();
        if (COMBO_ROLL_IN(65, 75) && spirit >= 400) {
            secondary_command_flags = COMMAND_236_B;
            break;
        }
        if (COMBO_ROLL_IN(75, 80) && spirit >= 400) {
            secondary_command_flags = COMMAND_623_B;
            break;
        }
        if (COMBO_ROLL_IN(80, 85) && spirit >= 400) {
            secondary_command_flags = COMMAND_214_B;
            break;
        }
        if (COMBO_ROLL_IN(85, 90) && spirit >= 400) {
            secondary_command_flags = COMMAND_214_C;
            break;
        }
        if (COMBO_ROLL_IN(90, 100) && hand_count > 0) {
            switch (hand[0].record_id) {
            case AliceCardLittleLegion:
                input_bc = 2;
                break;
            case AliceCardDollsWar:
                input_bc = 2;
                break;
            case AliceCardShanghaiDoll:
                if (attack_state.collision_result == CollisionHitConfirm)
                    input_bc = 2;
                break;
            case AliceCardHouraiDoll:
                if (attack_state.collision_result == CollisionHitConfirm)
                    input_bc = 2;
                break;
            }
        }
        break;
    case FighterAirAttackA:
        ROLL_COMBO();
        if (COMBO_ROLL_IN(0, 5) && distance_y < 50.0) {
            input_a = 1;
            input_horizontal = facing;
            input_vertical = 0;
            break;
        }
        if (COMBO_ROLL_IN(5, 10)) {
            input_a = 1;
            input_horizontal = 0;
            input_vertical = 1;
            break;
        }
        if (COMBO_ROLL_IN(15, 20) && spirit >= 300)
            PRESS_AND_BREAK(input_b, 0, OPPONENT_ELEVATION_AT_LEAST(30))
        if (COMBO_ROLL_IN(20, 22) && spirit >= 400) {
            secondary_command_flags = COMMAND_236_B;
            break;
        }
        if (COMBO_ROLL_IN(23, 24) && spirit >= 400) {
            secondary_command_flags = COMMAND_236_C;
            break;
        }
        if (COMBO_ROLL_IN(25, 30) && spirit >= 800)
            PRESS_AND_BREAK(input_c, 0, 0)
        if (COMBO_ROLL_IN(30, 35) && spirit >= 800)
            PRESS_AND_BREAK(input_c, facing, 0)
        if (COMBO_ROLL_IN(35, 40) && spirit >= 800)
            PRESS_AND_BREAK(input_c, 0, 1)
        if (COMBO_ROLL_IN(40, 60) && spirit >= 700) {
            secondary_command_flags = COMMAND_214_B;
            break;
        }
        break;
    case FighterAirAttack6A:
        ROLL_COMBO();
        if (COMBO_ROLL_IN(0, 40) && spirit >= 300)
            PRESS_AND_BREAK(input_b, 0, OPPONENT_ELEVATION_AT_LEAST(30))
        if (COMBO_ROLL_IN(40, 45) && spirit >= 800)
            PRESS_AND_BREAK(input_c, 0, 0)
        if (COMBO_ROLL_IN(45, 50) && spirit >= 800)
            PRESS_AND_BREAK(input_c, facing, 0)
        if (COMBO_ROLL_IN(50, 55) && spirit >= 800)
            PRESS_AND_BREAK(input_c, 0, 1)
        if (COMBO_ROLL_IN(55, 60) && spirit >= 400) {
            secondary_command_flags = COMMAND_236_B;
            break;
        }
        if (COMBO_ROLL_IN(60, 65) && spirit >= 400) {
            secondary_command_flags = COMMAND_236_C;
            break;
        }
        if (COMBO_ROLL_IN(65, 80) && spirit >= 700) {
            secondary_command_flags = COMMAND_214_B;
            break;
        }
        break;
    case FighterAirAttack2A:
        ROLL_CPU_COMBO_200();
        if (COMBO_ROLL_IN(50, 70) && spirit >= 300)
            PRESS_AND_BREAK(input_b, 0, OPPONENT_ELEVATION_AT_LEAST(30))
        if (COMBO_ROLL_IN(70, 75) && spirit >= 800)
            PRESS_AND_BREAK(input_c, 0, 0)
        if (COMBO_ROLL_IN(75, 80) && spirit >= 800)
            PRESS_AND_BREAK(input_c, facing, 0)
        if (COMBO_ROLL_IN(80, 85) && spirit >= 800)
            PRESS_AND_BREAK(input_c, 0, 1)
        if (COMBO_ROLL_IN(85, 90) && spirit >= 400) {
            primary_command_flags = COMMAND_DOUBLE_TAP_LEFT;
            break;
        }
        if (COMBO_ROLL_IN(90, 95) && spirit >= 400) {
            primary_command_flags = COMMAND_HIGH_JUMP_NEUTRAL;
            break;
        }
        break;
    case FighterAttackAA:
        ROLL_COMBO();
        if (COMBO_ROLL_IN(0, 90))
            PRESS_AND_BREAK(input_a, 0, 0)
        break;
    case FighterAttackAAA:
        ROLL_COMBO();
        if (COMBO_ROLL_IN(0, 50))
            PRESS_AND_BREAK(input_a, 0, 0)
        if (COMBO_ROLL_IN(50, 60)) {
            input_a = 2;
            input_horizontal = facing;
            input_vertical = 1;
            break;
        }
        if (COMBO_ROLL_IN(60, 70) && spirit >= 400)
            PRESS_AND_BREAK(input_a, 0, 0)
        if (COMBO_ROLL_IN(70, 80) && spirit >= 400 && attack_state.opponent->position_y == 0.0f)
            PRESS_AND_BREAK(input_a, 0, 1)
        break;
    case FighterShotB:
    case FighterShot6B:
        ROLL_CPU_COMBO_WITH_DELAY();
        if (COMBO_ROLL_IN(0, 10) && spirit >= 400)
            PRESS_AND_BREAK(input_c, 0, 1)
        if (COMBO_ROLL_IN(10, 20) && spirit >= 400) {
            secondary_command_flags = COMMAND_236_B;
            break;
        }
        if (COMBO_ROLL_IN(20, 25) && spirit >= 400) {
            secondary_command_flags = COMMAND_623_B;
            break;
        }
        if (COMBO_ROLL_IN(25, 30) && spirit >= 400) {
            secondary_command_flags = COMMAND_623_C;
            break;
        }
        if (COMBO_ROLL_IN(30, 35) && spirit >= 400 && distance_x < 180.0f) {
            secondary_command_flags = COMMAND_214_B;
            break;
        }
        if (COMBO_ROLL_IN(35, 40) && spirit >= 400 && distance_x < 280.0f) {
            secondary_command_flags = COMMAND_214_C;
            break;
        }
        if (COMBO_ROLL_IN(95, 100) && hand_count > 0) {
            ALICE_SEQUENCE_SWITCH();
        }
        break;
    case FighterShot2B:
        ROLL_COMBO();
        if (COMBO_ROLL_IN(0, 10) && spirit >= 400)
            PRESS_AND_BREAK(input_c, 0, 1)
        if (COMBO_ROLL_IN(10, 20) && spirit >= 400) {
            secondary_command_flags = COMMAND_236_B;
            break;
        }
        if (COMBO_ROLL_IN(20, 25) && spirit >= 400) {
            secondary_command_flags = COMMAND_623_B;
            break;
        }
        if (COMBO_ROLL_IN(25, 30) && spirit >= 400) {
            secondary_command_flags = COMMAND_623_C;
            break;
        }
        if (COMBO_ROLL_IN(30, 35) && spirit >= 400 && distance_x < 180.0f) {
            secondary_command_flags = COMMAND_214_B;
            break;
        }
        if (COMBO_ROLL_IN(35, 40) && spirit >= 400 && distance_x < 280.0f) {
            secondary_command_flags = COMMAND_214_C;
            break;
        }
        if (COMBO_ROLL_IN(95, 100) && hand_count > 0) {
            ALICE_SEQUENCE_SWITCH();
        }
        break;
    case FighterAirShotB:
    case FighterAirShot6B:
    case FighterAirShot2B:
        ROLL_CPU_COMBO_WITH_DELAY();
        if (COMBO_ROLL_IN(0, 10) && spirit >= 600) {
            input_c = 2;
            input_horizontal = facing;
            input_vertical = 1;
            break;
        }
        if (COMBO_ROLL_IN(10, 20) && spirit >= 600)
            PRESS_AND_BREAK(input_c, 0, 1)
        if (COMBO_ROLL_IN(20, 25) && spirit >= 400) {
            secondary_command_flags = COMMAND_236_B;
            break;
        }
        if (COMBO_ROLL_IN(25, 30) && spirit >= 400) {
            secondary_command_flags = COMMAND_623_B;
            break;
        }
        if (COMBO_ROLL_IN(25, 30) && spirit >= 400) {
            secondary_command_flags = COMMAND_623_C;
            break;
        }
        if (COMBO_ROLL_IN(30, 35) && spirit >= 400 && distance_x < 180.0f) {
            secondary_command_flags = COMMAND_214_B;
            break;
        }
        if (COMBO_ROLL_IN(35, 40) && spirit >= 400 && distance_x < 280.0f) {
            secondary_command_flags = COMMAND_214_C;
            break;
        }
        if (COMBO_ROLL_IN(95, 100) && hand_count > 0) {
            ALICE_SEQUENCE_SWITCH();
        }
        break;
    case FighterShotC:
    case FighterShot6C:
        ROLL_COMBO();
        if (COMBO_ROLL_IN(0, 10) && spirit >= 400 && distance_y < 150.0f) {
            secondary_command_flags = COMMAND_236_B;
            break;
        }
        if (COMBO_ROLL_IN(10, 15) && spirit >= 600) {
            secondary_command_flags = COMMAND_421_B;
            break;
        }
        if (COMBO_ROLL_IN(15, 20) && spirit >= 600) {
            secondary_command_flags = COMMAND_421_C;
            break;
        }
        if (COMBO_ROLL_IN(98, 100) && hand_count > 0) {
            ALICE_SEQUENCE_SWITCH();
        }
        break;
    case FighterAirShotC:
    case FighterAirShot6C:
    case FighterAirShot2C:
        ROLL_COMBO();
        if (COMBO_ROLL_IN(0, 5) && spirit >= 600 && distance_y < 150.0f) {
            secondary_command_flags = COMMAND_236_B;
            break;
        }
        if (COMBO_ROLL_IN(5, 10) && spirit >= 600 && distance_y < 150.0f) {
            secondary_command_flags = COMMAND_236_C;
            break;
        }
        break;
    }
#undef ALICE_SEQUENCE_SWITCH
#undef ROLL_CPU_COMBO_WITH_DELAY
#undef ROLL_CPU_COMBO_200

    // Common proposals, preserving independent RNG and sequence observations.
    if (cpu_input_plan == CPU_PLAN_UNSELECTED) {
        if (control_step == 0)
            control_step = selector_random_roll(100);
        if (((position_x > attack_state.opponent->position_x && facing == -1) ||
             (position_x < attack_state.opponent->position_x && facing == 1)) &&
            (attack_state.opponent->current_action <= FighterLastBeforeDownReaction ||
             attack_state.opponent->current_action >= FighterFirstAfterDownReaction)) {
#define PRESS_AND_DISPATCH(button, x, y) \
    {                                    \
        button = 2;                      \
        input_vertical = y;              \
        input_horizontal = x;            \
        goto policy_dispatch;            \
    }
            if (position_y == 0.0f) {
                if (attack_state.opponent->position_y == 0.0f) {
                    if (hand_count > 0) {
                        TRY_SPELL(distance_x > 200.0, 5, 200)
                        TRY_SPELL(distance_x > 300.0f && distance_x < 960.0, 5, 201)
                        TRY_SPELL(distance_x > 600.0f, 2, 202)
                        TRY_SPELL(distance_x > 200.0, 5, 203)
                        TRY_SPELL(distance_x > 200.0 && distance_x < 600.0f, 3, 204)
                        TRY_SPELL(distance_x > 600.0f, 2, 205)
                        TRY_SPELL(distance_x > 300.0f, 3, 206)
                    }
                    if (distance_x < 540.0f && distance_x > 120.0) {
                        if (RANDOM_BELOW(1000) <= 10 && spirit >= 800) {
                            secondary_command_flags = COMMAND_214_B;
                            goto policy_dispatch;
                        }
                        if (RANDOM_BELOW(1000) <= 10 && spirit >= 800) {
                            secondary_command_flags = COMMAND_214_C;
                            goto policy_dispatch;
                        }
                    }
                    if (distance_x > 400.0) {
                        if (RANDOM_BELOW(1000) <= 10 && spirit >= 600) {
                            secondary_command_flags = COMMAND_236_B;
                            goto policy_dispatch;
                        }
                        if (RANDOM_BELOW(1000) <= 10 && spirit >= 600) {
                            secondary_command_flags = COMMAND_236_C;
                            goto policy_dispatch;
                        }
                    }
                    if (distance_x <= 800.0 && distance_x >= 400.0 && RANDOM_BELOW(1000) < 15 &&
                        spirit >= 600) {
                        secondary_command_flags = COMMAND_623_C;
                        goto policy_dispatch;
                    }
                    if (doll_counters[PLACED_DOLL_COUNT] > 0 && RANDOM_BELOW(1000) < 15 &&
                        spirit >= 400) {
                        secondary_command_flags = COMMAND_2N2_C;
                        goto policy_dispatch;
                    }
                    if (distance_x <= 110.0) {
                        if (RANDOM_BELOW(1000) < 60)
                            PRESS_AND_DISPATCH(input_a, 0, 0)
                        if (distance_x > 80.0f && RANDOM_BELOW(1000) < 40)
                            PRESS_AND_DISPATCH(input_a, 0, 1)
                    }
                    if (RANDOM_BELOW(1000) < 75 && distance_x < 350.0f && distance_x > 80.0f) {
                        cpu_input_plan = CPU_PLAN_DASH_ATTACK_A;
                        control_delay = selector_random_roll(20) + 10;
                        goto policy_dispatch;
                    }
                    if (distance_x <= 300.0f && distance_x >= 60.0) {
                        if (RANDOM_BELOW(1000) < 20 && spirit >= 600) {
                            secondary_command_flags = COMMAND_623_B;
                            goto policy_dispatch;
                        }
                        if (distance_x < 210.0 && RANDOM_BELOW(1000) < 50) {
                            input_a = 2;
                            input_horizontal = facing;
                            input_vertical = 1;
                            goto policy_dispatch;
                        }
                    }
                    if (distance_x >= 250.0 && distance_x <= 500.0 && RANDOM_BELOW(1000) < 70)
                        PRESS_AND_DISPATCH(input_a, 0, 0)
                    if (distance_x >= 250.0 && distance_x <= 400.0 && RANDOM_BELOW(1000) < 30) {
                        input_a = 2;
                        input_horizontal = facing;
                        input_vertical = 0;
                        goto policy_dispatch;
                    }
                    if (control_count <= spirit) {
                        if (distance_x >= 120.0 && RANDOM_BELOW(1000) <= 5)
                            PRESS_AND_DISPATCH(input_b, 0, 0)
                        if (distance_x >= 200.0 && RANDOM_BELOW(1000) <= 5) {
                            input_b = 2;
                            input_horizontal = facing;
                            input_vertical = 0;
                            goto policy_dispatch;
                        }
                        if (distance_x >= 400.0) {
                            if (RANDOM_BELOW(1000) <= 5)
                                PRESS_AND_DISPATCH(input_b, 0, 0)
                            if (RANDOM_BELOW(1000) <= 5) {
                                input_b = 2;
                                input_horizontal = facing;
                                input_vertical = 0;
                            } else if (RANDOM_BELOW(1000) <= 5)
                                PRESS_AND_DISPATCH(input_b, 0, 1)
                        }
                    }
                } else {
                    if (distance_x < 520.0f && distance_x > 240.0) {
                        if (RANDOM_BELOW(1000) <= 5 && spirit >= 900) {
                            secondary_command_flags = COMMAND_214_B;
                            goto policy_dispatch;
                        }
                        if (RANDOM_BELOW(1000) <= 5 && spirit >= 900) {
                            secondary_command_flags = COMMAND_214_C;
                            goto policy_dispatch;
                        }
                    }
                    if (distance_x > 500.0) {
                        if (RANDOM_BELOW(1000) <= 10 && spirit >= 600) {
                            secondary_command_flags = COMMAND_236_B;
                            goto policy_dispatch;
                        }
                        if (RANDOM_BELOW(1000) <= 10 && spirit >= 600) {
                            secondary_command_flags = COMMAND_236_C;
                            goto policy_dispatch;
                        }
                    }
                    if (hand_count > 0) {
                        TRY_SPELL(distance_x > 300.0f, 10, 203)
                        TRY_SPELL(distance_x > 240.0 && distance_x < 720.0f && distance_y < 250.0,
                                  10, 201)
                        TRY_SPELL(distance_x > 200.0 && distance_x < 520.0f && distance_y < 300.0f,
                                  10, 204)
                        if (distance_x > 600.0f) {
                            if (RANDOM_BELOW(1000) < 2 &&
                                hand[0].record_id == AliceCardShanghaiDoll && distance_y < 50.0)
                                INPUT_DONE
                            if (RANDOM_BELOW(1000) < 2 &&
                                hand[0].record_id == AliceCardHouraiDoll && distance_y < 150.0f)
                                INPUT_DONE
                        }
                        if (distance_x > 300.0f && RANDOM_BELOW(1000) < 3 &&
                            hand[0].record_id == AliceCardSeekerDolls && distance_y < 400.0)
                            INPUT_DONE
                    }
                    if (distance_x <= 300.0f && distance_x >= 100.0 && distance_y > 50.0 &&
                        distance_y < 150.0f && RANDOM_BELOW(1000) < 10) {
                        input_a = 2;
                        input_horizontal = facing;
                        input_vertical = 1;
                        goto policy_dispatch;
                    }
                    if (RANDOM_BELOW(1000) < 75 && distance_x < 350.0f && distance_x > 80.0f &&
                        distance_y < 75.0f) {
                        cpu_input_plan = CPU_PLAN_DASH_ATTACK_A;
                        control_delay = selector_random_roll(20) + 10;
                        goto policy_dispatch;
                    }
                    if (control_count <= spirit) {
                        if (distance_x >= 400.0 && distance_y < 200.0 && RANDOM_BELOW(1000) <= 5)
                            PRESS_AND_DISPATCH(input_b, 0, 0)
                        if (distance_x >= 250.0) {
                            if (RANDOM_BELOW(1000) <= 5)
                                PRESS_AND_DISPATCH(input_c, 0, 0)
                            if (RANDOM_BELOW(1000) <= 5)
                                PRESS_AND_DISPATCH(input_c, 0, 1)
                        }
                    }
                }
            } else {
                if (attack_state.opponent->position_y == 0.0f) {
                    if (distance_x < 240.0 && distance_x > 120.0 && distance_y < 80.0f) {
                        if (RANDOM_BELOW(1000) <= 5 && spirit >= 600) {
                            secondary_command_flags = COMMAND_214_B;
                            goto policy_dispatch;
                        }
                        if (RANDOM_BELOW(1000) <= 5 && spirit >= 600) {
                            secondary_command_flags = COMMAND_214_C;
                            goto policy_dispatch;
                        }
                    }
                    if (distance_x <= (((velocity_x > 0.0f) + 1) * 120)) {
                        int const rising =
                            position_y < attack_state.opponent->position_y && velocity_y > 0.0f;
                        if (distance_y < (rising * 150 + 100) && RANDOM_BELOW(1000) < 20)
                            PRESS_AND_DISPATCH(input_a, 0, 0)
                    }
                    if (distance_x <= 300.0f && distance_x <= 150.0f && distance_y < 80.0f &&
                        RANDOM_BELOW(1000) < 10) {
                        input_a = 2;
                        input_horizontal = facing;
                        input_vertical = 0;
                        goto policy_dispatch;
                    }
                    if (distance_x <= ((velocity_x > 0.0f) * 120 + 180)) {
                        int const falling =
                            velocity_y < 0.0f && position_y > attack_state.opponent->position_y;
                        if (distance_y < ((falling + 3) * 50) && RANDOM_BELOW(1000) < 75)
                            PRESS_AND_DISPATCH(input_a, 0, 1)
                    }
                    if (control_count <= spirit) {
                        if (distance_x > ((distance_y < 200.0) * 180 + 120) &&
                            RANDOM_BELOW(1000) < 50) {
                            input_b = 2;
                            int const aim = atan2_degrees(
                                attack_state.opponent->position_y - position_y,
                                facing * (attack_state.opponent->position_x - position_x));
                            input_horizontal = 0;
                            input_vertical = -(static_cast<short>(aim)) >= 40;
                        }
                        if (distance_x > 250.0) {
                            if (RANDOM_BELOW(1000) < 5) {
                                input_c = 2;
                                input_vertical = 0;
                                input_horizontal = 0;
                            }
                            if (RANDOM_BELOW(1000) < 5 && distance_x > 480.0) {
                                input_c = 2;
                                input_vertical = 0;
                                input_horizontal = facing;
                            }
                            if (RANDOM_BELOW(1000) < 25 && distance_y > 100.0 &&
                                distance_x > 300.0f)
                                PRESS_AND_DISPATCH(input_c, 0, 1)
                        }
                    }
                } else {
                    if (distance_x < 240.0 && distance_x > 120.0 && distance_y < 80.0f) {
                        if (RANDOM_BELOW(1000) <= 5 && spirit >= 600) {
                            secondary_command_flags = COMMAND_214_B;
                            goto policy_dispatch;
                        }
                        if (RANDOM_BELOW(1000) <= 5 && spirit >= 600) {
                            secondary_command_flags = COMMAND_214_C;
                            goto policy_dispatch;
                        }
                    }
                    if (distance_x <= (((velocity_x > 0.0f) + 1) * 120)) {
                        int const rising =
                            position_y < attack_state.opponent->position_y && velocity_y > 0.0f;
                        if (distance_y < (rising * 150 + 100) && RANDOM_BELOW(1000) < 20)
                            PRESS_AND_DISPATCH(input_a, 0, 0)
                    }
                    if (distance_x <= 300.0f && distance_x <= 150.0f && distance_y < 80.0f &&
                        RANDOM_BELOW(1000) < 10) {
                        input_a = 2;
                        input_horizontal = facing;
                        input_vertical = 0;
                        goto policy_dispatch;
                    }
                    if (distance_x <= ((velocity_x > 0.0f) * 120 + 180)) {
                        int const falling =
                            velocity_y < 0.0f && position_y > attack_state.opponent->position_y;
                        if (distance_y < ((falling + 3) * 50) && RANDOM_BELOW(1000) < 75)
                            PRESS_AND_DISPATCH(input_a, 0, 1)
                    }
                    if (control_count <= spirit) {
                        if (distance_x > ((distance_y < 200.0) * 180 + 120) &&
                            RANDOM_BELOW(1000) < 50) {
                            input_b = 2;
                            int const aim = atan2_degrees(
                                attack_state.opponent->position_y - position_y,
                                facing * (attack_state.opponent->position_x - position_x));
                            input_horizontal = 0;
                            input_vertical = -(static_cast<short>(aim)) >= 40;
                        }
                        if (distance_x > 250.0) {
                            if (RANDOM_BELOW(1000) < 5) {
                                input_c = 2;
                                input_vertical = 0;
                                input_horizontal = 0;
                            }
                            if (RANDOM_BELOW(1000) < 5 && distance_x > 480.0) {
                                input_c = 2;
                                input_vertical = 0;
                                input_horizontal = facing;
                            }
                            if (RANDOM_BELOW(1000) < 25 && distance_y > 100.0 &&
                                distance_x > 300.0f)
                                PRESS_AND_DISPATCH(input_c, 0, 1)
                        }
                    }
                }
            }
#undef PRESS_AND_DISPATCH
#undef INPUT_DONE
        }
    }
policy_dispatch:

    // Final movement policy, with independently checked Alice windows.
    switch (cpu_input_plan) {
    case CPU_PLAN_UNSELECTED: {
        if (control_delay > 0)
            return;
        int const roll = selector_random_roll(100);
        control_phase = roll;
        // Read the member itself: caching the range in a local changes the signed comparisons.
        if (position_y == 0.0f) {
            if (attack_state.opponent->position_y == 0.0f) {
                if (distance_x <= 110.0) {
                    if (PHASE_IN(0, 2))
                        CHOOSE_PLAN(CPU_PLAN_JUMP_NEUTRAL)
                    if (PHASE_IN(3, 5))
                        CHOOSE_PLAN(CPU_PLAN_HIGH_JUMP_NEUTRAL)
                    if (PHASE_IN(6, 8))
                        CHOOSE_PLAN(CPU_PLAN_JUMP_RIGHT)
                    if (PHASE_IN(9, 11))
                        CHOOSE_PLAN(CPU_PLAN_HIGH_JUMP_BACK)
                    if (BACK_TO_WALL) {
                        if (PHASE_IN(40, 44))
                            CHOOSE_PLAN(CPU_PLAN_JUMP_FORWARD)
                        if (PHASE_IN(45, 49))
                            CHOOSE_PLAN(CPU_PLAN_HIGH_JUMP_FORWARD)
                    }
                    if (PHASE_IN(50, 74))
                        CHOOSE_PLAN_FOR((facing == 1) + CPU_PLAN_WALK_RIGHT, 30, 30)
                    if (PHASE_IN(75, 89) && AWAY_FROM_WALL)
                        CHOOSE_PLAN_FOR((facing == 1) + CPU_PLAN_DASH_FORWARD, 30, 0)
                    WAIT_FOR(10)
                }
                if (distance_x <= 480.0) {
                    if (PHASE_IN(0, 2))
                        CHOOSE_PLAN(CPU_PLAN_JUMP_NEUTRAL)
                    if (PHASE_IN(3, 5))
                        CHOOSE_PLAN(CPU_PLAN_HIGH_JUMP_NEUTRAL)
                    if (PHASE_IN(6, 8))
                        CHOOSE_PLAN(CPU_PLAN_JUMP_RIGHT)
                    if (PHASE_IN(9, 11))
                        CHOOSE_PLAN(CPU_PLAN_HIGH_JUMP_BACK)
                    if (PHASE_IN(12, 14))
                        CHOOSE_PLAN(CPU_PLAN_JUMP_FORWARD)
                    if (PHASE_IN(15, 16))
                        CHOOSE_PLAN(CPU_PLAN_HIGH_JUMP_FORWARD)
                    if (BACK_TO_WALL) {
                        if (PHASE_IN(20, 24))
                            CHOOSE_PLAN(CPU_PLAN_JUMP_FORWARD)
                        if (PHASE_IN(25, 29))
                            CHOOSE_PLAN(CPU_PLAN_HIGH_JUMP_FORWARD)
                    }
                    if (PHASE_IN(30, 39))
                        CHOOSE_PLAN_FOR((facing == -1) + CPU_PLAN_WALK_RIGHT, 30, 15)
                    if (PHASE_IN(40, 54))
                        CHOOSE_PLAN_FOR((facing == -1) + CPU_PLAN_DASH_FORWARD, 30, 15)
                    if (PHASE_IN(55, 69))
                        CHOOSE_PLAN_FOR((facing == 1) + CPU_PLAN_WALK_RIGHT, 30, 15)
                    if (PHASE_IN(70, 89))
                        CHOOSE_PLAN_FOR((facing == 1) + CPU_PLAN_DASH_FORWARD, 30, 0)
                    WAIT_FOR(10)
                }
                if (distance_x >= 650.0f) {
                    if (PHASE_IN(0, 2))
                        CHOOSE_PLAN(CPU_PLAN_JUMP_NEUTRAL)
                    if (PHASE_IN(3, 12))
                        CHOOSE_PLAN(CPU_PLAN_HIGH_JUMP_NEUTRAL)
                    if (PHASE_IN(13, 14))
                        CHOOSE_PLAN(CPU_PLAN_JUMP_RIGHT)
                    if (PHASE_IN(15, 17))
                        CHOOSE_PLAN(CPU_PLAN_HIGH_JUMP_BACK)
                    if (PHASE_IN(18, 26))
                        CHOOSE_PLAN(CPU_PLAN_JUMP_FORWARD)
                    if (PHASE_IN(27, 35))
                        CHOOSE_PLAN(CPU_PLAN_HIGH_JUMP_FORWARD)
                    if (PHASE_IN(36, 44))
                        CHOOSE_PLAN_FOR((facing == -1) + CPU_PLAN_WALK_RIGHT, 30, 30)
                    if (PHASE_IN(45, 84))
                        CHOOSE_PLAN_FOR(CPU_PLAN_DASH_FORWARD, 30, 60)
                    if (PHASE_IN(85, 86) && AWAY_FROM_WALL)
                        CHOOSE_PLAN_FOR((facing == 1) + CPU_PLAN_WALK_RIGHT, 30, 15)
                    if (PHASE_IN(87, 89) && AWAY_FROM_WALL)
                        CHOOSE_PLAN_FOR((facing == 1) + CPU_PLAN_DASH_FORWARD, 30, 0)
                    WAIT_FOR(10)
                }
                if (!(distance_x >= 380.0f))
                    return;
                if (PHASE_IN(0, 2))
                    CHOOSE_PLAN(CPU_PLAN_JUMP_NEUTRAL)
                if (PHASE_IN(3, 5))
                    CHOOSE_PLAN(CPU_PLAN_HIGH_JUMP_NEUTRAL)
                if (PHASE_IN(6, 8))
                    CHOOSE_PLAN(CPU_PLAN_JUMP_RIGHT)
                if (PHASE_IN(9, 11))
                    CHOOSE_PLAN(CPU_PLAN_HIGH_JUMP_BACK)
                if (PHASE_IN(12, 14))
                    CHOOSE_PLAN(CPU_PLAN_JUMP_FORWARD)
                if (PHASE_IN(15, 17))
                    CHOOSE_PLAN(CPU_PLAN_HIGH_JUMP_FORWARD)
                if (BACK_TO_WALL) {
                    if (PHASE_IN(20, 29))
                        CHOOSE_PLAN(CPU_PLAN_JUMP_FORWARD)
                    if (PHASE_IN(30, 39))
                        CHOOSE_PLAN(CPU_PLAN_HIGH_JUMP_FORWARD)
                }
                if (PHASE_IN(30, 54))
                    CHOOSE_PLAN_FOR((facing == -1) + CPU_PLAN_WALK_RIGHT, 30, 10)
                if (PHASE_IN(55, 84))
                    CHOOSE_PLAN_FOR((facing == -1) + CPU_PLAN_DASH_FORWARD, 30, 0)
                if (PHASE_IN(80, 88))
                    CHOOSE_PLAN_FOR((facing == 1) + CPU_PLAN_WALK_RIGHT, 30, 30)
                if (PHASE_IN(88, 99))
                    CHOOSE_PLAN_FOR((facing == 1) + CPU_PLAN_DASH_FORWARD, 30, 0)
                WAIT_FOR(10)
            }
            if (distance_x <= 110.0) {
                if (distance_y > 100.0) {
                    if (PHASE_IN(0, 1))
                        CHOOSE_PLAN(CPU_PLAN_JUMP_NEUTRAL)
                    if (PHASE_IN(2, 3) && distance_y >= 200.0)
                        CHOOSE_PLAN(CPU_PLAN_HIGH_JUMP_NEUTRAL)
                    if (PHASE_IN(4, 5))
                        CHOOSE_PLAN(CPU_PLAN_JUMP_RIGHT)
                    if (PHASE_IN(6, 10) && distance_y >= 200.0)
                        CHOOSE_PLAN(CPU_PLAN_HIGH_JUMP_BACK)
                }
                if (BACK_TO_WALL && PHASE_IN(25, 49) && distance_y >= 250.0)
                    CHOOSE_PLAN_FOR((facing == -1) + CPU_PLAN_DASH_FORWARD, 30, 15)
                if (PHASE_IN(50, 69))
                    CHOOSE_PLAN_FOR((facing == 1) + CPU_PLAN_WALK_RIGHT, 30, 20)
                if (PHASE_IN(70, 79))
                    CHOOSE_PLAN_FOR((facing == 1) + CPU_PLAN_DASH_FORWARD, 30, 0)
                WAIT_FOR(10)
            }
            if (distance_x <= 480.0) {
                if (PHASE_IN(0, 2))
                    CHOOSE_PLAN(CPU_PLAN_JUMP_NEUTRAL)
                if (PHASE_IN(3, 6) && distance_y >= 200.0)
                    CHOOSE_PLAN(CPU_PLAN_HIGH_JUMP_NEUTRAL)
                if (PHASE_IN(7, 10))
                    CHOOSE_PLAN(CPU_PLAN_JUMP_RIGHT)
                if (PHASE_IN(11, 16) && distance_y >= 200.0)
                    CHOOSE_PLAN(CPU_PLAN_HIGH_JUMP_BACK)
                if (BACK_TO_WALL && PHASE_IN(35, 50) && distance_y >= 400.0)
                    CHOOSE_PLAN_FOR((facing == -1) + CPU_PLAN_DASH_FORWARD, 30, 15)
                if (PHASE_IN(50, 69))
                    CHOOSE_PLAN_FOR((facing == 1) + CPU_PLAN_WALK_RIGHT, 30, 15)
                if (PHASE_IN(70, 84))
                    CHOOSE_PLAN_FOR((facing == -1) + CPU_PLAN_WALK_RIGHT, 30, 15)
                if (PHASE_IN(85, 94))
                    CHOOSE_PLAN_FOR((facing == 1) + CPU_PLAN_DASH_FORWARD, 30, 0)
                WAIT_FOR(10)
            }
            if (distance_x >= 580.0f) {
                if (PHASE_IN(0, 3))
                    CHOOSE_PLAN(CPU_PLAN_JUMP_NEUTRAL)
                if (PHASE_IN(4, 9))
                    CHOOSE_PLAN(CPU_PLAN_HIGH_JUMP_NEUTRAL)
                if (PHASE_IN(10, 11))
                    CHOOSE_PLAN(CPU_PLAN_JUMP_RIGHT)
                if (PHASE_IN(12, 13))
                    CHOOSE_PLAN(CPU_PLAN_HIGH_JUMP_BACK)
                if (PHASE_IN(14, 20))
                    CHOOSE_PLAN(CPU_PLAN_JUMP_FORWARD)
                if (PHASE_IN(21, 25))
                    CHOOSE_PLAN(CPU_PLAN_HIGH_JUMP_FORWARD)
                if (PHASE_IN(40, 54))
                    CHOOSE_PLAN_FOR((facing == -1) + CPU_PLAN_WALK_RIGHT, 30, 20)
                if (PHASE_IN(55, 95))
                    CHOOSE_PLAN_FOR((facing == -1) + CPU_PLAN_DASH_FORWARD, 30, 45)
                WAIT_FOR(10)
            }
            if (!(distance_x >= 240.0))
                return;
            if (PHASE_IN(0, 1))
                CHOOSE_PLAN(CPU_PLAN_JUMP_NEUTRAL)
            if (PHASE_IN(2, 3))
                CHOOSE_PLAN(CPU_PLAN_HIGH_JUMP_NEUTRAL)
            if (PHASE_IN(4, 7))
                CHOOSE_PLAN(CPU_PLAN_JUMP_RIGHT)
            if (PHASE_IN(8, 13))
                CHOOSE_PLAN(CPU_PLAN_HIGH_JUMP_BACK)
            if (BACK_TO_WALL) {
                if (PHASE_IN(40, 49))
                    CHOOSE_PLAN(CPU_PLAN_JUMP_FORWARD)
                if (PHASE_IN(50, 59))
                    CHOOSE_PLAN(CPU_PLAN_HIGH_JUMP_FORWARD)
            }
            if (PHASE_IN(50, 54))
                CHOOSE_PLAN_FOR((facing == -1) + CPU_PLAN_WALK_RIGHT, 30, 10)
            if (PHASE_IN(55, 79))
                CHOOSE_PLAN_FOR((facing == -1) + CPU_PLAN_DASH_FORWARD, 30, 20)
            if (PHASE_IN(80, 94))
                CHOOSE_PLAN_FOR((facing == 1) + CPU_PLAN_WALK_RIGHT, 40, 30)
            if (PHASE_IN(95, 99))
                cpu_input_plan = (facing == 1) + CPU_PLAN_DASH_FORWARD;
            WAIT_FOR(10)
        }
        if (attack_state.opponent->position_y == 0.0f) {
            if (attack_state.opponent->position_y != 0.0f)
                return;
            if (distance_x <= 110.0) {
                if (BACK_TO_WALL) {
                    if (PHASE_IN(0, 29) && distance_y > 200.0)
                        CHOOSE_PLAN_FOR((facing == -1) + CPU_PLAN_DASH_FORWARD, 30, 15)
                    if (PHASE_IN(30, 44))
                        CHOOSE_PLAN_FOR(CPU_PLAN_FLY_UP_FORWARD, 30, 15)
                }
                if (PHASE_IN(45, 59) && distance_y > 150.0f)
                    CHOOSE_PLAN_FOR((facing == 1) + CPU_PLAN_DASH_FORWARD, 30, 0)
                WAIT_FOR(60)
            }
            if (distance_x <= 480.0) {
                if (BACK_TO_WALL) {
                    if (PHASE_IN(0, 29) && distance_y > 100.0)
                        CHOOSE_PLAN_FOR((facing == -1) + CPU_PLAN_DASH_FORWARD, 30, 0)
                    if (PHASE_IN(30, 44))
                        CHOOSE_PLAN_FOR(CPU_PLAN_FLY_UP_FORWARD, 30, 15)
                }
                if (PHASE_IN(45, 54))
                    CHOOSE_PLAN_FOR((facing == -1) + CPU_PLAN_DASH_FORWARD, 30, 20)
                if (PHASE_IN(55, 64))
                    CHOOSE_PLAN_FOR((facing == 1) + CPU_PLAN_DASH_FORWARD, 30, 0)
                WAIT_FOR(40)
            }
            if (distance_x >= 600.0f) {
                if (PHASE_IN(0, 34))
                    CHOOSE_PLAN_FOR((facing == -1) + CPU_PLAN_DASH_FORWARD, 30, 20)
                if (PHASE_IN(35, 39))
                    CHOOSE_PLAN_FOR((facing == 1) + CPU_PLAN_DASH_FORWARD, 30, 10)
                WAIT_FOR(10)
            }
            if (!(distance_x >= 240.0))
                return;
            if (PHASE_IN(0, 9))
                CHOOSE_PLAN_FOR((facing == -1) + CPU_PLAN_DASH_FORWARD, 15, 15)
            if (PHASE_IN(10, 19))
                CHOOSE_PLAN_FOR(CPU_PLAN_FLY_UP_FORWARD, 30, 30)
            if (PHASE_IN(20, 24))
                CHOOSE_PLAN_FOR(CPU_PLAN_FLY_UP, 30, 20)
            if (PHASE_IN(45, 54))
                CHOOSE_PLAN_FOR((facing == -1) + CPU_PLAN_DASH_FORWARD, 30, 0)
            if (PHASE_IN(55, 64))
                CHOOSE_PLAN_FOR((facing == 1) + CPU_PLAN_DASH_FORWARD, 20, 15)
            WAIT_FOR(10)
        }
        if (distance_x <= 110.0) {
            if (PHASE_IN(0, 5))
                CHOOSE_PLAN_FOR((facing == 1) + CPU_PLAN_DASH_FORWARD, 30, 0)
            if (!(distance_y > 320.0f))
                WAIT_FOR(60)
            if (position_y < attack_state.opponent->position_y) {
                if (PHASE_IN(5, 9))
                    CHOOSE_PLAN_FOR(CPU_PLAN_FLY_UP, 30, 15)
                if (PHASE_IN(10, 14))
                    CHOOSE_PLAN_FOR(CPU_PLAN_FLY_UP_FORWARD, 30, 15)
                if (PHASE_IN(15, 24))
                    CHOOSE_PLAN_FOR((facing == -1) + CPU_PLAN_DASH_FORWARD, 30, 0)
            }
            if (position_y > attack_state.opponent->position_y) {
                if (PHASE_IN(25, 27))
                    CHOOSE_PLAN_FOR(CPU_PLAN_FLY_DOWN, 20, 5)
                if (PHASE_IN(28, 31))
                    CHOOSE_PLAN_FOR(CPU_PLAN_FLY_DOWN_FORWARD, 20, 5)
                if (PHASE_IN(32, 35))
                    CHOOSE_PLAN_FOR(CPU_PLAN_FLY_DOWN_BACK, 20, 5)
                if (PHASE_IN(36, 39))
                    CHOOSE_PLAN_FOR((facing == 1) + CPU_PLAN_DASH_FORWARD, 30, 0)
            }
            WAIT_FOR(60)
        }
        if (distance_x <= 480.0) {
            if (BACK_TO_WALL) {
                if (PHASE_IN(0, 14) && position_y > attack_state.opponent->position_y)
                    CHOOSE_PLAN_FOR(CPU_PLAN_FLY_UP_FORWARD, 30, 15)
                if (PHASE_IN(15, 29) && distance_y > 150.0f)
                    CHOOSE_PLAN_FOR((facing == -1) + CPU_PLAN_DASH_FORWARD, 30, 0)
            }
            if (PHASE_IN(30, 34))
                CHOOSE_PLAN_FOR((facing == -1) + CPU_PLAN_DASH_FORWARD, 30, 0)
            if (PHASE_IN(35, 44))
                CHOOSE_PLAN_FOR((facing == 1) + CPU_PLAN_DASH_FORWARD, 30, 0)
            if (PHASE_IN(45, 47))
                CHOOSE_PLAN_FOR(CPU_PLAN_FLY_DOWN, 20, 5)
            if (PHASE_IN(48, 50))
                CHOOSE_PLAN_FOR(CPU_PLAN_FLY_DOWN_FORWARD, 20, 5)
            if (PHASE_IN(51, 54))
                CHOOSE_PLAN_FOR(CPU_PLAN_FLY_DOWN_BACK, 20, 5)
            WAIT_FOR(60)
        }
        if (distance_x >= 600.0f) {
            if (PHASE_IN(0, 3))
                CHOOSE_PLAN_FOR((facing == -1) + CPU_PLAN_DASH_FORWARD, 30, 0)
            if (PHASE_IN(4, 5))
                CHOOSE_PLAN_FOR((facing == 1) + CPU_PLAN_DASH_FORWARD, 30, 0)
            WAIT_FOR(30)
        }
        if (!(distance_x >= 320.0f))
            return;
        if (PHASE_IN(0, 4))
            CHOOSE_PLAN_FOR((facing == -1) + CPU_PLAN_DASH_FORWARD, 30, 0)
        if (PHASE_IN(5, 9))
            CHOOSE_PLAN_FOR((facing == 1) + CPU_PLAN_DASH_FORWARD, 30, 0)
        if (PHASE_IN(45, 47))
            CHOOSE_PLAN_FOR(CPU_PLAN_FLY_DOWN, 20, 5)
        if (PHASE_IN(48, 50))
            CHOOSE_PLAN_FOR(CPU_PLAN_FLY_DOWN_FORWARD, 20, 5)
        if (PHASE_IN(51, 54))
            CHOOSE_PLAN_FOR(CPU_PLAN_FLY_DOWN_BACK, 20, 5)
        WAIT_FOR(40)
    }
    case CPU_PLAN_WALK_RIGHT:
        input_horizontal = 1;
        if (control_delay > 0)
            break;
        cpu_input_plan = CPU_PLAN_UNSELECTED;
        if (RANDOM_BELOW(100) <= 10)
            control_delay = selector_random_roll(60);
        break;
    case CPU_PLAN_WALK_LEFT:
        input_horizontal = -1;
        if (control_delay > 0)
            break;
        cpu_input_plan = CPU_PLAN_UNSELECTED;
        if (RANDOM_BELOW(100) <= 10)
            control_delay = selector_random_roll(60);
        break;
    case CPU_PLAN_JUMP_FORWARD:
        input_horizontal = facing;
        input_vertical = -1;
        if (position_y > 0.0f) {
            cpu_input_plan = CPU_PLAN_UNSELECTED;
            if (RANDOM_BELOW(100) <= 100)
                control_delay = selector_random_roll(60);
        }
        break;
    case CPU_PLAN_JUMP_NEUTRAL:
        input_horizontal = 0;
        input_vertical = -1;
        if (position_y > 0.0f) {
            cpu_input_plan = CPU_PLAN_UNSELECTED;
            if (RANDOM_BELOW(100) <= 100)
                control_delay = selector_random_roll(60);
        }
        break;
    case CPU_PLAN_JUMP_RIGHT:
        input_horizontal = 1;
        input_vertical = -1;
        if (position_y > 0.0f) {
            cpu_input_plan = CPU_PLAN_UNSELECTED;
            if (RANDOM_BELOW(100) <= 100)
                control_delay = selector_random_roll(60);
        }
        break;
    case CPU_PLAN_HIGH_JUMP_FORWARD:
        primary_command_flags = COMMAND_HIGH_JUMP_FORWARD;
        if (position_y > 0.0f) {
            cpu_input_plan = CPU_PLAN_UNSELECTED;
            if (RANDOM_BELOW(100) <= 100)
                control_delay = selector_random_roll(60);
        }
        break;
    case CPU_PLAN_HIGH_JUMP_NEUTRAL:
        primary_command_flags = COMMAND_HIGH_JUMP_NEUTRAL;
        if (position_y > 0.0f) {
            cpu_input_plan = CPU_PLAN_UNSELECTED;
            if (RANDOM_BELOW(100) <= 100)
                control_delay = selector_random_roll(60);
        }
        break;
    case CPU_PLAN_HIGH_JUMP_BACK:
        primary_command_flags = COMMAND_HIGH_JUMP_BACK;
        if (position_y > 0.0f) {
            cpu_input_plan = CPU_PLAN_UNSELECTED;
            if (RANDOM_BELOW(100) <= 100)
                control_delay = selector_random_roll(60);
        }
        break;
    case CPU_PLAN_DASH_FORWARD:
        input_horizontal = facing;
        input_vertical = 0;
        primary_command_flags = facing == 1 ? COMMAND_DOUBLE_TAP_RIGHT : COMMAND_DOUBLE_TAP_LEFT;
        if (current_action == FighterGroundDashForward || current_action == FighterAirDashForward) {
            if (control_delay <= 0) {
                cpu_input_plan = CPU_PLAN_UNSELECTED;
                if (RANDOM_BELOW(100) <= 100)
                    control_delay = selector_random_roll(60);
            }
        } else
            cpu_input_plan = CPU_PLAN_UNSELECTED;
        break;
    case CPU_PLAN_DASH_BACK:
        input_horizontal = -facing;
        input_vertical = 0;
        primary_command_flags = facing == -1 ? COMMAND_DOUBLE_TAP_RIGHT : COMMAND_DOUBLE_TAP_LEFT;
        if (current_action == FighterGroundDashBack || current_action == FighterAirDashBack) {
            if (control_delay <= 0) {
                cpu_input_plan = CPU_PLAN_UNSELECTED;
                if (RANDOM_BELOW(100) <= 100)
                    control_delay = selector_random_roll(60);
            }
        } else
            cpu_input_plan = CPU_PLAN_UNSELECTED;
        break;
    case CPU_PLAN_FLY_UP_FORWARD:
        input_horizontal = facing;
        input_vertical = -1;
        input_d = 1;
        if (current_action == FighterFlight) {
            if (control_delay <= 0) {
                cpu_input_plan = CPU_PLAN_UNSELECTED;
                if (RANDOM_BELOW(100) <= 100)
                    control_delay = selector_random_roll(60);
            }
        } else
            cpu_input_plan = CPU_PLAN_UNSELECTED;
        break;
    case CPU_PLAN_FLY_UP:
        input_horizontal = 0;
        input_vertical = -1;
        input_d = 1;
        if (current_action == FighterFlight) {
            if (control_delay <= 0) {
                cpu_input_plan = CPU_PLAN_UNSELECTED;
                if (RANDOM_BELOW(100) <= 100)
                    control_delay = selector_random_roll(60);
            }
        } else
            cpu_input_plan = CPU_PLAN_UNSELECTED;
        break;
    case CPU_PLAN_FLY_UP_BACK:
        input_horizontal = -facing;
        input_vertical = -1;
        input_d = 1;
        if (current_action == FighterFlight) {
            if (control_delay <= 0) {
                cpu_input_plan = CPU_PLAN_UNSELECTED;
                if (RANDOM_BELOW(100) <= 100)
                    control_delay = selector_random_roll(60);
            }
        } else
            cpu_input_plan = CPU_PLAN_UNSELECTED;
        break;
    case CPU_PLAN_FLY_FORWARD:
        input_horizontal = facing;
        input_vertical = 0;
        input_d = 1;
        if (current_action == FighterFlight) {
            if (control_delay <= 0) {
                cpu_input_plan = CPU_PLAN_UNSELECTED;
                if (RANDOM_BELOW(100) <= 100)
                    control_delay = selector_random_roll(60);
            }
        } else
            cpu_input_plan = CPU_PLAN_UNSELECTED;
        break;
    case CPU_PLAN_FLY_BACK:
        input_horizontal = -facing;
        input_vertical = 0;
        input_d = 1;
        if (current_action == FighterFlight) {
            if (control_delay <= 0) {
                cpu_input_plan = CPU_PLAN_UNSELECTED;
                if (RANDOM_BELOW(100) <= 100)
                    control_delay = selector_random_roll(60);
            }
        } else
            cpu_input_plan = CPU_PLAN_UNSELECTED;
        break;
    case CPU_PLAN_FLY_DOWN_FORWARD:
        input_horizontal = facing;
        input_vertical = 1;
        input_d = 1;
        if (current_action == FighterFlight) {
            if (control_delay <= 0) {
                cpu_input_plan = CPU_PLAN_UNSELECTED;
                if (RANDOM_BELOW(100) <= 100)
                    control_delay = selector_random_roll(60);
            }
        } else
            cpu_input_plan = CPU_PLAN_UNSELECTED;
        break;
    case CPU_PLAN_FLY_DOWN:
        input_horizontal = 0;
        input_vertical = 1;
        input_d = 1;
        if (current_action == FighterFlight) {
            if (control_delay <= 0) {
                cpu_input_plan = CPU_PLAN_UNSELECTED;
                if (RANDOM_BELOW(100) <= 100)
                    control_delay = selector_random_roll(60);
            }
        } else
            cpu_input_plan = CPU_PLAN_UNSELECTED;
        break;
    case CPU_PLAN_FLY_DOWN_BACK:
        input_horizontal = -facing;
        input_vertical = 1;
        input_d = 1;
        if (current_action == FighterFlight) {
            if (control_delay <= 0) {
                cpu_input_plan = CPU_PLAN_UNSELECTED;
                if (RANDOM_BELOW(100) <= 100)
                    control_delay = selector_random_roll(60);
            }
        } else
            cpu_input_plan = CPU_PLAN_UNSELECTED;
        break;
    case CPU_PLAN_DASH_ATTACK_A:
        input_horizontal = facing;
        input_vertical = 0;
        input_a = 0;
        primary_command_flags = facing == 1 ? COMMAND_DOUBLE_TAP_RIGHT : COMMAND_DOUBLE_TAP_LEFT;
        input_b = 0;
        input_c = 0;
        input_d = 0;
        if (control_delay <= 0) {
            cpu_input_plan = CPU_PLAN_UNSELECTED;
            if (RANDOM_BELOW(100) <= 100)
                control_delay = selector_random_roll(60);
            break;
        }
        if (current_action == FighterGroundDashForward && distance_x < 220.0)
            input_a = 2;
        break;
    default:
        break;
    }
}
