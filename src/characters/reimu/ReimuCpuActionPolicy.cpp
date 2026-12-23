#include "battle/spell/Spell.hpp"
#include "engine/AngleAtan2.hpp"
#include "battle/collision/CollisionResults.hpp"
#include "characters/CpuInputPlan.hpp"
#include "characters/FighterCommandBits.hpp"

#include "../../battle/collision/Collision.hpp"

#include <stdlib.h>
#include "characters/RosterFighters.hpp"
#include "characters/reimu/ReimuActions.hpp"
#include "battle/collision/OutcomeRandom.hpp"
#include "engine/Mt19937.hpp"
#include "characters/CpuPolicyMacros.hpp"

using namespace th105;

void Reimu::update_cpu_action_policy()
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
            if (distance_x < 220.0 && RANDOM_BELOW(1000) < 85 && distance_y < 50.0) {
                input_horizontal = facing;
                input_a = 2;
            } else if (distance_x >= 400.0 && distance_x <= 600.0f && distance_y < 80.0f &&
                       RANDOM_BELOW(1000) < 50) {
                input_horizontal = facing;
                input_b = 2;
            } else if (distance_x >= 200.0 && distance_x <= 350.0f && distance_y < 150.0f &&
                       RANDOM_BELOW(1000) < 50) {
                input_horizontal = facing;
                input_c = 2;
            }
        }
        break;
    case FighterAttackA:
        ROLL_COMBO();
        if (COMBO_ROLL_IN(10, 90))
            PRESS_AND_BREAK(input_a, 0, 0)
        if (cpu_combo_roll >= 90)
            PRESS_AND_BREAK(input_a, facing, 0)
        break;
    case FighterAttackFarA:
        ROLL_COMBO();
        if (COMBO_ROLL_IN(30, 65))
            PRESS_AND_BREAK(input_a, facing, 0)
        if (COMBO_ROLL_IN(65, 80) && spirit >= 400)
            PRESS_AND_BREAK(input_b, 0, 0)
        if (COMBO_ROLL_IN(80, 95) && spirit >= 400 && attack_state.opponent->position_y == 0.0f)
            PRESS_AND_BREAK(input_b, 0, 1)
        break;
    case FighterAttack6A:
        ROLL_COMBO();
        if (COMBO_ROLL_IN(0, 30) && spirit >= 300)
            PRESS_AND_BREAK(input_b, 0, 0)
        if (COMBO_ROLL_IN(30, 50) && spirit >= 400)
            PRESS_AND_BREAK(input_c, 0, 0)
        if (skill_levels[ReimuLevelShouchiShoutenkyaku] == 0 &&
            attack_state.collision_result == th105::CollisionHitConfirm && COMBO_ROLL_IN(60, 95) &&
            spirit >= 200 &&
            ((facing == 1 && position_x > 880.0) || (facing == -1 && position_x < 300.0f))) {
            secondary_command_flags = COMMAND_623_B;
            break;
        }
        if (COMBO_ROLL_IN(60, 65) && spirit >= 200 && attack_state.opponent->position_y == 0.0f)
            PRESS_AND_BREAK(input_b, 0, 1)
        if (COMBO_ROLL_IN(65, 75) && spirit >= 400) {
            secondary_command_flags = COMMAND_236_B;
            break;
        }
        if (COMBO_ROLL_IN(75, 76) && spirit >= 400) {
            secondary_command_flags = COMMAND_421_B;
            break;
        }
        if (COMBO_ROLL_IN(77, 78) && spirit >= 400) {
            secondary_command_flags = COMMAND_421_C;
            break;
        }
        if (COMBO_ROLL_IN(79, 81) && spirit >= 400 &&
            attack_state.collision_result != th105::CollisionHitConfirm) {
            secondary_command_flags = COMMAND_214_B;
            break;
        }
        if (skill_levels[ReimuLevelKeibakujin] >= 1 && COMBO_ROLL_IN(82, 84) && spirit >= 400 &&
            attack_state.collision_result != th105::CollisionHitConfirm) {
            secondary_command_flags = COMMAND_214_C;
            break;
        }
        if (COMBO_ROLL_IN(95, 100) && hand_count > 0) {
            switch (hand[0].record_id) {
            case ReimuCardMusouMyouju:
                input_bc = 2;
                break;
            case ReimuCardMusouFuuin:
                input_bc = 2;
                break;
            case FighterSpellCardFirst + 2:
                input_bc = 2;
                break;
            case FighterSpellCardFirst + 4:
                if (attack_state.collision_result == th105::CollisionHitConfirm &&
                    ((facing == 1 && position_x > 880.0) ||
                     (facing == -1 && position_x < 300.0f))) {
                    input_bc = 2;
                    break;
                }
            case FighterSpellCardFirst + 5:
                input_bc = 2;
                break;
            case ReimuCardHappouKibakujin:
                if (attack_state.collision_result == th105::CollisionHitConfirm &&
                    ((facing == 1 && position_x > 880.0) ||
                     (facing == -1 && position_x < 300.0f))) {
                    input_bc = 2;
                    break;
                }
            case ReimuCardOnmyouHougyoku:
                if (attack_state.collision_result == th105::CollisionHitConfirm &&
                    ((facing == 1 && position_x > 880.0) ||
                     (facing == -1 && position_x < 300.0f))) {
                    input_bc = 2;
                    break;
                }
            case ReimuCardOnmyouKishinGyoku:
                input_bc = 2;
                break;
            case FighterSpellCardFirst + 12:
                input_bc = 2;
                break;
            case ReimuCardTenhaFuujinkyaku:
                if (attack_state.collision_result == th105::CollisionHitConfirm &&
                    ((facing == 1 && position_x > 980.0) || (facing == -1 && position_x < 200.0)))
                    input_bc = 2;
                break;
            }
        }
        break;
    case FighterAttack2A:
        ROLL_COMBO();
        if (COMBO_ROLL_IN(30, 65))
            PRESS_AND_BREAK(input_a, facing, 0)
        if (COMBO_ROLL_IN(65, 80) && spirit >= 400)
            PRESS_AND_BREAK(input_b, 0, 0)
        if (COMBO_ROLL_IN(80, 95) && spirit >= 400 && attack_state.opponent->position_y == 0.0f)
            PRESS_AND_BREAK(input_b, 0, 1)
        if (COMBO_ROLL_IN(95, 100) && hand_count > 0) {
            switch (hand[0].record_id) {
            case ReimuCardMusouMyouju:
            case ReimuCardMusouFuuin:
                input_bc = 2;
                break;
            case ReimuCardOnmyouHougyoku:
                if (attack_state.collision_result == th105::CollisionHitConfirm &&
                    ((facing == 1 && position_x > 880.0) ||
                     (facing == -1 && position_x < 300.0f))) {
                    input_bc = 2;
                    break;
                }
            case ReimuCardTenhaFuujinkyaku:
                if (attack_state.collision_result == th105::CollisionHitConfirm &&
                    ((facing == 1 && position_x > 980.0) || (facing == -1 && position_x < 200.0)))
                    input_bc = 2;
                break;
            }
        }
        break;
    case FighterAttack3A:
        ROLL_COMBO();
        if (COMBO_ROLL_IN(65, 75) && spirit >= 400) {
            secondary_command_flags = COMMAND_236_B;
            break;
        }
        if (COMBO_ROLL_IN(75, 80) && spirit >= 400) {
            secondary_command_flags = COMMAND_421_B;
            break;
        }
        if (COMBO_ROLL_IN(80, 85) && spirit >= 400) {
            secondary_command_flags = COMMAND_421_C;
            break;
        }
        if (COMBO_ROLL_IN(95, 100) && hand_count > 0) {
            switch (hand[0].record_id) {
            case ReimuCardMusouMyouju:
                input_bc = 2;
                break;
            case ReimuCardMusouFuuin:
                input_bc = 2;
                break;
            case ReimuCardMeijuAntou:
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
            secondary_command_flags = COMMAND_421_B;
            break;
        }
        if (COMBO_ROLL_IN(80, 85) && spirit >= 400) {
            secondary_command_flags = COMMAND_421_C;
            break;
        }
        if (COMBO_ROLL_IN(85, 100) && hand_count > 0 &&
            hand[0].record_id == ReimuCardTenhaFuujinkyaku &&
            attack_state.collision_result == th105::CollisionHitConfirm)
            input_bc = 2;
        break;
    case FighterAirAttackA:
        ROLL_COMBO();
        if (COMBO_ROLL_IN(0, 15) && attack_state.opponent->position_y > position_y) {
            input_a = 1;
            input_horizontal = facing;
            input_vertical = 0;
            break;
        }
        if (COMBO_ROLL_IN(15, 25) && spirit >= 300)
            PRESS_AND_BREAK(input_b, 0, OPPONENT_ELEVATION_AT_LEAST(30))
        if (COMBO_ROLL_IN(25, 30) && spirit >= 400) {
            secondary_command_flags = COMMAND_236_B;
            break;
        }
        if (COMBO_ROLL_IN(30, 40) && spirit >= 400) {
            secondary_command_flags = COMMAND_421_B;
            break;
        }
        if (COMBO_ROLL_IN(40, 45) && spirit >= 400) {
            secondary_command_flags = COMMAND_421_C;
            break;
        }
        if (COMBO_ROLL_IN(95, 100) && hand_count > 0 && hand[0].record_id == ReimuCardMeijuAntou)
            input_bc = 2;
        break;
    case FighterAirAttack6A:
        ROLL_COMBO();
        if (COMBO_ROLL_IN(0, 30) && spirit >= 300)
            PRESS_AND_BREAK(input_b, 0, OPPONENT_ELEVATION_AT_LEAST(30))
        if (COMBO_ROLL_IN(35, 40) && spirit >= 400) {
            secondary_command_flags = COMMAND_236_B;
            break;
        }
        if (COMBO_ROLL_IN(40, 42) && spirit >= 400) {
            secondary_command_flags = COMMAND_421_B;
            break;
        }
        if (COMBO_ROLL_IN(42, 44) && spirit >= 400) {
            secondary_command_flags = COMMAND_421_C;
            break;
        }
        if (COMBO_ROLL_IN(95, 100) && hand_count > 0 && hand[0].record_id == ReimuCardMeijuAntou)
            input_bc = 2;
        break;
    case FighterAirAttack2A:
        ROLL_COMBO();
        if (COMBO_ROLL_IN(0, 25) && spirit >= 300)
            PRESS_AND_BREAK(input_b, 0, OPPONENT_ELEVATION_AT_LEAST(20))
        if (COMBO_ROLL_IN(25, 35) && spirit >= 300)
            PRESS_AND_BREAK(input_c, 0, 1)
        if (COMBO_ROLL_IN(40, 45) && spirit >= 400) {
            secondary_command_flags = COMMAND_421_B;
            break;
        }
        if (COMBO_ROLL_IN(45, 50) && spirit >= 400) {
            secondary_command_flags = COMMAND_421_C;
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
        if (COMBO_ROLL_IN(50, 75))
            PRESS_AND_BREAK(input_a, facing, 0)
        if (COMBO_ROLL_IN(75, 80) && spirit >= 400)
            PRESS_AND_BREAK(input_a, 0, 0)
        if (COMBO_ROLL_IN(80, 85) && spirit >= 400 && attack_state.opponent->position_y == 0.0f)
            PRESS_AND_BREAK(input_a, 0, 1)
        break;
    case FighterShotB:
    case FighterShot6B:
        ROLL_COMBO();
        if (COMBO_ROLL_IN(0, 10) && spirit >= 400)
            PRESS_AND_BREAK(input_c, 0, 1)
        if (COMBO_ROLL_IN(10, 20) && spirit >= 400) {
            secondary_command_flags = COMMAND_236_B;
            break;
        }
        if (COMBO_ROLL_IN(20, 25) && spirit >= 400) {
            secondary_command_flags = COMMAND_421_B;
            break;
        }
        if (COMBO_ROLL_IN(25, 30) && spirit >= 400) {
            secondary_command_flags = COMMAND_421_C;
            break;
        }
        if (COMBO_ROLL_IN(95, 100) && hand_count > 0) {
            switch (hand[0].record_id) {
            case ReimuCardMusouMyouju:
                input_bc = 2;
                break;
            case ReimuCardMusouFuuin:
                input_bc = 2;
                break;
            case ReimuCardOnmyouHougyoku:
                if (attack_state.collision_result == th105::CollisionHitConfirm &&
                    distance_x < 300.0f)
                    input_bc = 2;
                break;
            }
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
            secondary_command_flags = COMMAND_421_B;
            break;
        }
        if (COMBO_ROLL_IN(25, 30) && spirit >= 400) {
            secondary_command_flags = COMMAND_421_C;
            break;
        }
        break;
    case FighterAirShotB:
    case FighterAirShot6B:
    case FighterAirShot2B:
        ROLL_COMBO();
        if (COMBO_ROLL_IN(0, 5) && spirit >= 400)
            PRESS_AND_BREAK(input_c, 0, 1)
        if (COMBO_ROLL_IN(5, 20) && spirit >= 400 && distance_y < 150.0f) {
            secondary_command_flags = COMMAND_236_B;
            break;
        }
        if (COMBO_ROLL_IN(20, 25) && spirit >= 400) {
            secondary_command_flags = COMMAND_421_B;
            break;
        }
        if (COMBO_ROLL_IN(25, 30) && spirit >= 400) {
            secondary_command_flags = COMMAND_421_C;
            break;
        }
        if (COMBO_ROLL_IN(30, 32) && spirit >= 400 && distance_y < 100.0) {
            secondary_command_flags = COMMAND_214_B;
            break;
        }
        if (COMBO_ROLL_IN(32, 34) && spirit >= 400 && distance_y < 100.0) {
            secondary_command_flags = COMMAND_214_C;
            break;
        }
        if (COMBO_ROLL_IN(95, 100) && hand_count > 0) {
            switch (hand[0].record_id) {
            case ReimuCardMusouMyouju:
                input_bc = 2;
                break;
            case ReimuCardMusouFuuin:
                input_bc = 2;
                break;
            }
        }
        break;
    case FighterShotC:
    case FighterShot6C:
        ROLL_COMBO();
        if (COMBO_ROLL_IN(0, 10) && spirit >= 400 && distance_y < 150.0f) {
            secondary_command_flags = COMMAND_236_B;
            break;
        }
        if (COMBO_ROLL_IN(10, 15) && spirit >= 400) {
            secondary_command_flags = COMMAND_421_B;
            break;
        }
        if (COMBO_ROLL_IN(15, 20) && spirit >= 400) {
            secondary_command_flags = COMMAND_421_C;
            break;
        }
        if (COMBO_ROLL_IN(95, 100) && hand_count > 0) {
            switch (hand[0].record_id) {
            case ReimuCardMusouMyouju:
                input_bc = 2;
                break;
            case ReimuCardMeijuAntou:
                input_bc = 2;
                break;
            }
        }
        break;
    case FighterAirShotC:
        ROLL_COMBO();
        if (COMBO_ROLL_IN(0, 15) && spirit >= 600 && distance_y < 150.0f) {
            secondary_command_flags = COMMAND_236_B;
            break;
        }
        if (COMBO_ROLL_IN(20, 25) && spirit >= 600) {
            secondary_command_flags = COMMAND_421_B;
            break;
        }
        if (COMBO_ROLL_IN(25, 30) && spirit >= 600) {
            secondary_command_flags = COMMAND_421_C;
            break;
        }
        if (COMBO_ROLL_IN(95, 100) && hand_count > 0) {
            switch (hand[0].record_id) {
            case ReimuCardMusouMyouju:
                input_bc = 2;
                break;
            case ReimuCardMeijuAntou:
                input_bc = 2;
                break;
            }
        }
        break;
    case FighterAirShot2C:
        ROLL_COMBO();
        if (COMBO_ROLL_IN(20, 25) && spirit >= 600) {
            secondary_command_flags = COMMAND_421_B;
            break;
        }
        if (COMBO_ROLL_IN(25, 30) && spirit >= 600) {
            secondary_command_flags = COMMAND_421_C;
            break;
        }
        break;
    }

    if (cpu_input_plan == CPU_PLAN_UNSELECTED) {
        if (control_step == 0)
            control_step = selector_random_roll(100);
        if (((position_x > attack_state.opponent->position_x && facing == -1) ||
             (position_x < attack_state.opponent->position_x && facing == 1)) &&
            (attack_state.opponent->current_action <= FighterLastBeforeDownReaction ||
             attack_state.opponent->current_action >= FighterFirstAfterDownReaction))
            do {
#define TRY_SPELL_IF_HELD(condition, limit, sequence)                    \
    if ((condition) && hand_count > 0 && RANDOM_BELOW(1000) < (limit) && \
        hand[0].record_id == (sequence))                                 \
    INPUT_DONE
#define PRESS_VERTICAL_FIRST_AND_BREAK(button, x, y) \
    {                                                \
        (button) = 2;                                \
        input_vertical = (y);                        \
        input_horizontal = (x);                      \
        break;                                       \
    }
                if (position_y == 0.0f) {
                    if (attack_state.opponent->position_y == 0.0f) {
                        if (distance_x <= 90.0f) {
                            if (RANDOM_BELOW(1000) < 75)
                                PRESS_VERTICAL_FIRST_AND_BREAK(input_a, 0, 0)
                            if (RANDOM_BELOW(1000) < 10 &&
                                skill_levels[ReimuLevelShouchiShoutenkyaku] == 0 && spirit <= 800) {
                                secondary_command_flags = COMMAND_421_B;
                                break;
                            }
                            if (hand_count > 0 && RANDOM_BELOW(1000) < 10 &&
                                hand[0].record_id == ReimuCardTenhaFuujinkyaku)
                                INPUT_DONE
                        }
                        if (RANDOM_BELOW(1000) < 75 && distance_x < 350.0f && distance_x > 120.0) {
                            cpu_input_plan = CPU_PLAN_DASH_ATTACK_A;
                            control_delay = selector_random_roll(20) + 10;
                            break;
                        }
                        TRY_SPELL_IF_HELD(distance_x < 280.0f, 10, 206)
                        TRY_SPELL_IF_HELD(distance_x > 240.0, 10, 210)
                        TRY_SPELL_IF_HELD(distance_x > 240.0, 10, 201)
                        TRY_SPELL_IF_HELD(distance_x > 180.0f, 20, 200)
                        TRY_SPELL_IF_HELD(distance_x > 320.0f, 10, 208)
                        if (distance_x <= 240.0 && distance_x >= 90.0f) {
                            if (RANDOM_BELOW(1000) < 20 && spirit >= 600) {
                                secondary_command_flags = COMMAND_421_B;
                                break;
                            }
                            if (RANDOM_BELOW(1000) < 20 && spirit >= 600) {
                                secondary_command_flags = COMMAND_421_C;
                                break;
                            }
                            if (RANDOM_BELOW(1000) < 100)
                                PRESS_VERTICAL_FIRST_AND_BREAK(input_a, 0, 0)
                            if (RANDOM_BELOW(1000) < 125)
                                PRESS_VERTICAL_FIRST_AND_BREAK(input_a, 0, 1)
                            if (RANDOM_BELOW(1000) < 50) {
                                input_horizontal = facing;
                                input_a = 2;
                                input_vertical = 0;
                                break;
                            }
                        }
                        if (distance_x <= 180.0f && distance_x >= 120.0 &&
                            RANDOM_BELOW(1000) <= 50) {
                            input_a = 2;
                            input_horizontal = facing;
                            input_vertical = 1;
                            break;
                        }
                        if (distance_x < 520.0f && distance_x > 180.0f) {
                            if (RANDOM_BELOW(1000) <= 10 && spirit >= 400) {
                                secondary_command_flags = COMMAND_214_B;
                                break;
                            }
                            if (RANDOM_BELOW(1000) <= 10 && spirit >= 400) {
                                secondary_command_flags = COMMAND_214_C;
                                break;
                            }
                        }
                        if (control_count <= spirit) {
                            if (distance_x >= 120.0 && RANDOM_BELOW(1000) <= 5)
                                PRESS_VERTICAL_FIRST_AND_BREAK(input_b, 0, 1)
                            if (distance_x >= 180.0f) {
                                if (RANDOM_BELOW(1000) <= 10)
                                    PRESS_VERTICAL_FIRST_AND_BREAK(input_b, 0, 0)
                                if (distance_x >= 240.0 && RANDOM_BELOW(1000) <= 5) {
                                    input_c = 2;
                                    input_vertical = 0;
                                    input_horizontal = 0;
                                }
                            }
                        }
                    } else {
                        if (distance_x < 520.0f && distance_x > 240.0) {
                            if (RANDOM_BELOW(1000) <= 5 && spirit >= 600) {
                                secondary_command_flags = COMMAND_214_B;
                                break;
                            }
                            if (RANDOM_BELOW(1000) <= 5 && spirit >= 600) {
                                secondary_command_flags = COMMAND_214_C;
                                break;
                            }
                        }
                        TRY_SPELL_IF_HELD(distance_x < 280.0f, 10, 206)
                        TRY_SPELL_IF_HELD(distance_x > 240.0, 10, 210)
                        TRY_SPELL_IF_HELD(distance_x > 240.0, 10, 201)
                        if (distance_x > 180.0f && hand_count > 0 && RANDOM_BELOW(1000) < 20 &&
                            hand[0].record_id == ReimuCardMusouMyouju && distance_y < 150.0f)
                            INPUT_DONE
                        TRY_SPELL_IF_HELD(distance_x > 320.0f, 10, 208)
                        if (distance_x <= 90.0f && distance_y < 80.0f && RANDOM_BELOW(1000) < 5 &&
                            skill_levels[ReimuLevelShouchiShoutenkyaku] == 0) {
                            secondary_command_flags = COMMAND_421_B;
                            break;
                        }
                        if (distance_x <= 150.0f && distance_y > 250.0 && RANDOM_BELOW(1000) < 5 &&
                            skill_levels[ReimuLevelShouchiShoutenkyaku] == 0) {
                            secondary_command_flags = COMMAND_421_C;
                            break;
                        }
                        if (RANDOM_BELOW(1000) < 75 && distance_x < 350.0f && distance_x > 120.0 &&
                            distance_y < 75.0f) {
                            cpu_input_plan = CPU_PLAN_DASH_ATTACK_A;
                            control_delay = selector_random_roll(20) + 10;
                            break;
                        }
                        if (distance_x <= 240.0 && distance_x >= 150.0f) {
                            if (RANDOM_BELOW(1000) < 10 && spirit >= 600) {
                                secondary_command_flags = COMMAND_421_B;
                                break;
                            }
                            if (RANDOM_BELOW(1000) < 20 && distance_y < 100.0) {
                                input_horizontal = facing;
                                input_a = 2;
                                input_vertical = 0;
                                break;
                            }
                        }
                        if (distance_x <= 200.0 && distance_x >= 100.0 && distance_y > 50.0 &&
                            distance_y < 150.0f && RANDOM_BELOW(1000) < 10) {
                            input_a = 2;
                            input_horizontal = facing;
                            input_vertical = 1;
                            break;
                        }
                        if (control_count <= spirit) {
                            if (distance_x > 480.0 && RANDOM_BELOW(1000) < 10 && spirit >= 600)
                                secondary_command_flags = COMMAND_421_B;
                            else if (distance_x <= 150.0f && RANDOM_BELOW(1000) <= 5) {
                                input_c = 2;
                                input_vertical = 1;
                                input_horizontal = 0;
                            }
                        }
                    }
                } else if (attack_state.opponent->position_y == 0.0f) {
                    TRY_SPELL_IF_HELD(distance_x > 240.0 && distance_y < 100.0, 10, 201)
                    if (distance_x > 180.0f && hand_count > 0 && RANDOM_BELOW(1000) < 20 &&
                        hand[0].record_id == ReimuCardMusouMyouju && distance_y < 150.0f)
                        INPUT_DONE
                    TRY_SPELL_IF_HELD(distance_x > 320.0f, 10, 208)
                    if (distance_x < 520.0f && distance_x > 180.0f) {
                        if (RANDOM_BELOW(1000) <= 5 && spirit >= 600) {
                            secondary_command_flags = COMMAND_214_B;
                            break;
                        }
                        if (RANDOM_BELOW(1000) <= 5 && spirit >= 600) {
                            secondary_command_flags = COMMAND_214_C;
                            break;
                        }
                    }
                    if (distance_x <= (((velocity_x > 0.0f) + 1) * 120)) {
                        int const rising =
                            (position_y < attack_state.opponent->position_y && velocity_y > 0.0f);
                        if (distance_y < (rising * 150 + 100) && RANDOM_BELOW(1000) < 50)
                            PRESS_VERTICAL_FIRST_AND_BREAK(input_a, 0, 0)
                    }
                    if (distance_x <= ((velocity_x > 0.0f) * 120 + 180)) {
                        int const falling =
                            (velocity_y < 0.0f && position_y > attack_state.opponent->position_y);
                        if (distance_y < ((falling + 3) * 50) && RANDOM_BELOW(1000) < 75)
                            PRESS_VERTICAL_FIRST_AND_BREAK(input_a, 0, 1)
                    }
                    if (control_count <= spirit) {
                        if (distance_x > ((distance_y < 200.0) * 180 + 120) &&
                            RANDOM_BELOW(1000) < 50) {
                            input_b = 2;
                            int const aim = atan2_degrees(
                                attack_state.opponent->position_y - position_y,
                                facing * (attack_state.opponent->position_x - position_x));
                            input_horizontal = 0;
                            input_vertical = -(static_cast<short>(aim)) >= 30;
                        }
                        if (distance_x > 250.0 && distance_y < 200.0 && RANDOM_BELOW(1000) < 20) {
                            input_c = 2;
                            input_vertical = 0;
                            input_horizontal = 0;
                        }
                        if (distance_x < 300.0f && distance_y > 200.0 &&
                            position_y > attack_state.opponent->position_y &&
                            RANDOM_BELOW(1000) < 25) {
                            input_c = 2;
                            input_vertical = 1;
                            input_horizontal = 0;
                        }
                    }
                } else {
                    TRY_SPELL_IF_HELD(distance_x > 240.0 && distance_y < 100.0, 10, 201)
                    if (distance_x > 120.0 && hand_count > 0 && RANDOM_BELOW(1000) < 20 &&
                        hand[0].record_id == ReimuCardMusouMyouju && distance_y < 150.0f)
                        INPUT_DONE
                    TRY_SPELL_IF_HELD(distance_x > 320.0f, 10, 208)
                    if (RANDOM_BELOW(1000) < 10 && spirit >= 600) {
                        secondary_command_flags = COMMAND_421_B;
                        break;
                    }
                    if (RANDOM_BELOW(1000) < 10 && spirit >= 600) {
                        secondary_command_flags = COMMAND_421_C;
                        break;
                    }
                    if (distance_x <= (((velocity_x > 0.0f) + 1) * 120)) {
                        int const rising =
                            (position_y < attack_state.opponent->position_y && velocity_y > 0.0f);
                        if (distance_y < (rising * 150 + 100) && RANDOM_BELOW(1000) < 50)
                            PRESS_VERTICAL_FIRST_AND_BREAK(input_a, 0, 0)
                    }
                    if (distance_x <= ((velocity_x > 0.0f) * 120 + 180)) {
                        int const falling =
                            (velocity_y < 0.0f && position_y > attack_state.opponent->position_y);
                        if (distance_y < ((falling + 2) * 50) && RANDOM_BELOW(1000) < 75)
                            PRESS_VERTICAL_FIRST_AND_BREAK(input_a, 0, 1)
                    }
                    if (distance_x <= 210.0 && distance_x >= 90.0f && distance_y < 100.0 &&
                        position_y < attack_state.opponent->position_y && RANDOM_BELOW(1000) < 75) {
                        input_horizontal = facing;
                        input_a = 2;
                        input_vertical = 0;
                        break;
                    }
                    if (distance_x > ((distance_y < 200.0) * 180 + 120) &&
                        RANDOM_BELOW(1000) < 50) {
                        input_b = 2;
                        int const aim = atan2_degrees(
                            attack_state.opponent->position_y - position_y,
                            facing * (attack_state.opponent->position_x - position_x));
                        input_horizontal = 0;
                        input_vertical = -(static_cast<short>(aim)) >= 30;
                    }
                    if (distance_x > 250.0 && distance_y < 200.0 && RANDOM_BELOW(1000) < 20) {
                        input_c = 2;
                        input_vertical = 0;
                        input_horizontal = 0;
                    }
                    if (distance_x < 300.0f && distance_y > 200.0 &&
                        position_y > attack_state.opponent->position_y && RANDOM_BELOW(1000) < 25) {
                        input_c = 2;
                        input_vertical = 0;
                        input_horizontal = 0;
                    }
                }
#undef PRESS_VERTICAL_FIRST_AND_BREAK
#undef TRY_SPELL_IF_HELD
            } while (0);
    }

    switch (cpu_input_plan) {
    case CPU_PLAN_UNSELECTED: {
        if (control_delay > 0)
            return;
        int const roll = selector_random_roll(100);
        control_phase = roll;
        if (position_y == 0.0f) {
            if (attack_state.opponent->position_y == 0.0f) {
                if (distance_x <= 90.0f) {
                    if (PHASE_IN(0, 9))
                        CHOOSE_PLAN(CPU_PLAN_JUMP_NEUTRAL)
                    if (PHASE_IN(10, 14))
                        CHOOSE_PLAN(CPU_PLAN_HIGH_JUMP_NEUTRAL)
                    if (PHASE_IN(15, 29))
                        CHOOSE_PLAN(CPU_PLAN_JUMP_RIGHT)
                    if (PHASE_IN(30, 39))
                        CHOOSE_PLAN(CPU_PLAN_HIGH_JUMP_BACK)
                    if (BACK_TO_WALL) {
                        if (PHASE_IN(40, 44))
                            CHOOSE_PLAN(CPU_PLAN_JUMP_FORWARD)
                        if (PHASE_IN(45, 49))
                            CHOOSE_PLAN(CPU_PLAN_HIGH_JUMP_FORWARD)
                    }
                    if (PHASE_IN(50, 74))
                        CHOOSE_PLAN_FOR((facing == 1) + CPU_PLAN_WALK_RIGHT, 30, 15)
                    if (PHASE_IN(75, 89) && AWAY_FROM_WALL)
                        CHOOSE_PLAN_FOR((facing == 1) + CPU_PLAN_DASH_FORWARD, 30, 0)
                    WAIT_FOR(10)
                }
                if (distance_x <= 240.0) {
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
                if (distance_x >= 520.0f) {
                    if (PHASE_IN(0, 4))
                        CHOOSE_PLAN(CPU_PLAN_JUMP_NEUTRAL)
                    if (PHASE_IN(5, 9))
                        CHOOSE_PLAN(CPU_PLAN_HIGH_JUMP_NEUTRAL)
                    if (PHASE_IN(10, 14))
                        CHOOSE_PLAN(CPU_PLAN_JUMP_RIGHT)
                    if (PHASE_IN(15, 17))
                        CHOOSE_PLAN(CPU_PLAN_HIGH_JUMP_BACK)
                    if (PHASE_IN(18, 24))
                        CHOOSE_PLAN(CPU_PLAN_JUMP_FORWARD)
                    if (PHASE_IN(25, 29))
                        CHOOSE_PLAN(CPU_PLAN_HIGH_JUMP_FORWARD)
                    if (PHASE_IN(30, 44))
                        CHOOSE_PLAN_FOR((facing == -1) + CPU_PLAN_WALK_RIGHT, 30, 30)
                    if (PHASE_IN(45, 79))
                        CHOOSE_PLAN_FOR(CPU_PLAN_DASH_FORWARD, 30, 60)
                    if (PHASE_IN(80, 82) && AWAY_FROM_WALL)
                        CHOOSE_PLAN_FOR((facing == 1) + CPU_PLAN_WALK_RIGHT, 30, 15)
                    if (PHASE_IN(83, 89) && AWAY_FROM_WALL)
                        CHOOSE_PLAN_FOR((facing == 1) + CPU_PLAN_DASH_FORWARD, 30, 0)
                    WAIT_FOR(10)
                }
                if (!(distance_x >= 240.0))
                    return;
                if (PHASE_IN(0, 2))
                    CHOOSE_PLAN(CPU_PLAN_JUMP_NEUTRAL)
                if (PHASE_IN(3, 5))
                    CHOOSE_PLAN(CPU_PLAN_HIGH_JUMP_NEUTRAL)
                if (PHASE_IN(6, 8))
                    CHOOSE_PLAN(CPU_PLAN_JUMP_RIGHT)
                if (PHASE_IN(9, 11))
                    CHOOSE_PLAN(CPU_PLAN_HIGH_JUMP_BACK)
                if (PHASE_IN(12, 15))
                    CHOOSE_PLAN(CPU_PLAN_JUMP_FORWARD)
                if (PHASE_IN(16, 18))
                    CHOOSE_PLAN(CPU_PLAN_HIGH_JUMP_FORWARD)
                if (BACK_TO_WALL) {
                    if (PHASE_IN(20, 29))
                        CHOOSE_PLAN(CPU_PLAN_JUMP_FORWARD)
                    if (PHASE_IN(30, 39))
                        CHOOSE_PLAN(CPU_PLAN_HIGH_JUMP_FORWARD)
                }
                if (PHASE_IN(40, 54))
                    CHOOSE_PLAN_FOR((facing == -1) + CPU_PLAN_WALK_RIGHT, 30, 10)
                if (PHASE_IN(55, 79))
                    CHOOSE_PLAN_FOR((facing == -1) + CPU_PLAN_DASH_FORWARD, 30, 0)
                if (PHASE_IN(80, 84))
                    CHOOSE_PLAN_FOR((facing == 1) + CPU_PLAN_WALK_RIGHT, 30, 10)
                if (PHASE_IN(85, 99))
                    CHOOSE_PLAN_FOR((facing == 1) + CPU_PLAN_DASH_FORWARD, 30, 0)
                WAIT_FOR(10)
            }
            if (distance_x <= 90.0f) {
                if (distance_y > 100.0) {
                    if (PHASE_IN(0, 6))
                        CHOOSE_PLAN(CPU_PLAN_JUMP_NEUTRAL)
                    if (PHASE_IN(7, 10) && distance_y >= 200.0)
                        CHOOSE_PLAN(CPU_PLAN_HIGH_JUMP_NEUTRAL)
                    if (PHASE_IN(11, 18))
                        CHOOSE_PLAN(CPU_PLAN_JUMP_RIGHT)
                    if (PHASE_IN(19, 24) && distance_y >= 200.0)
                        CHOOSE_PLAN(CPU_PLAN_HIGH_JUMP_BACK)
                }
                if (BACK_TO_WALL && PHASE_IN(25, 49) && distance_y >= 250.0)
                    CHOOSE_PLAN_FOR((facing == -1) + CPU_PLAN_DASH_FORWARD, 30, 15)
                if (PHASE_IN(50, 69))
                    CHOOSE_PLAN_FOR((facing == 1) + CPU_PLAN_WALK_RIGHT, 30, 15)
                if (PHASE_IN(70, 74))
                    CHOOSE_PLAN_FOR((facing == 1) + CPU_PLAN_DASH_FORWARD, 30, 0)
                WAIT_FOR(10)
            }
            if (distance_x <= 240.0) {
                if (PHASE_IN(0, 6))
                    CHOOSE_PLAN(CPU_PLAN_JUMP_NEUTRAL)
                if (PHASE_IN(7, 10) && distance_y >= 200.0)
                    CHOOSE_PLAN(CPU_PLAN_HIGH_JUMP_NEUTRAL)
                if (PHASE_IN(11, 18))
                    CHOOSE_PLAN(CPU_PLAN_JUMP_RIGHT)
                if (PHASE_IN(19, 24) && distance_y >= 200.0)
                    CHOOSE_PLAN(CPU_PLAN_HIGH_JUMP_BACK)
                if (BACK_TO_WALL && PHASE_IN(35, 50) && distance_y >= 400.0)
                    CHOOSE_PLAN_FOR((facing == -1) + CPU_PLAN_DASH_FORWARD, 30, 15)
                if (PHASE_IN(50, 69))
                    CHOOSE_PLAN_FOR((facing == 1) + CPU_PLAN_WALK_RIGHT, 30, 15)
                if (PHASE_IN(70, 74))
                    CHOOSE_PLAN_FOR((facing == 1) + CPU_PLAN_DASH_FORWARD, 30, 0)
                WAIT_FOR(10)
            }
            if (distance_x >= 520.0f) {
                if (PHASE_IN(0, 9))
                    CHOOSE_PLAN(CPU_PLAN_JUMP_NEUTRAL)
                if (PHASE_IN(10, 19))
                    CHOOSE_PLAN(CPU_PLAN_HIGH_JUMP_NEUTRAL)
                if (PHASE_IN(20, 24))
                    CHOOSE_PLAN(CPU_PLAN_JUMP_RIGHT)
                if (PHASE_IN(25, 29))
                    CHOOSE_PLAN(CPU_PLAN_HIGH_JUMP_BACK)
                if (PHASE_IN(30, 39))
                    CHOOSE_PLAN(CPU_PLAN_JUMP_FORWARD)
                if (PHASE_IN(40, 49))
                    CHOOSE_PLAN(CPU_PLAN_HIGH_JUMP_FORWARD)
                if (PHASE_IN(50, 54))
                    CHOOSE_PLAN_FOR((facing == -1) + CPU_PLAN_WALK_RIGHT, 30, 15)
                if (PHASE_IN(55, 95))
                    CHOOSE_PLAN_FOR((facing == -1) + CPU_PLAN_DASH_FORWARD, 30, 45)
                WAIT_FOR(10)
            }
            if (!(distance_x >= 240.0))
                return;
            if (PHASE_IN(0, 6))
                CHOOSE_PLAN(CPU_PLAN_JUMP_NEUTRAL)
            if (PHASE_IN(7, 12))
                CHOOSE_PLAN(CPU_PLAN_HIGH_JUMP_NEUTRAL)
            if (PHASE_IN(13, 20))
                CHOOSE_PLAN(CPU_PLAN_JUMP_RIGHT)
            if (PHASE_IN(21, 30))
                CHOOSE_PLAN(CPU_PLAN_HIGH_JUMP_BACK)
            if (BACK_TO_WALL) {
                if (PHASE_IN(40, 49))
                    CHOOSE_PLAN(CPU_PLAN_JUMP_FORWARD)
                if (PHASE_IN(50, 59))
                    CHOOSE_PLAN(CPU_PLAN_HIGH_JUMP_FORWARD)
            }
            if (PHASE_IN(60, 64))
                CHOOSE_PLAN_FOR((facing == -1) + CPU_PLAN_WALK_RIGHT, 30, 10)
            if (PHASE_IN(65, 79))
                CHOOSE_PLAN_FOR((facing == -1) + CPU_PLAN_DASH_FORWARD, 30, 20)
            if (PHASE_IN(80, 89))
                CHOOSE_PLAN_FOR((facing == 1) + CPU_PLAN_WALK_RIGHT, 40, 10)
            if (PHASE_IN(90, 99))
                cpu_input_plan = (facing == 1) + CPU_PLAN_DASH_FORWARD;
            WAIT_FOR(10)
        }
        if (attack_state.opponent->position_y == 0.0f) {
            if (attack_state.opponent->position_y != 0.0f)
                return;
            if (distance_x <= 90.0f) {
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
            if (distance_x <= 240.0) {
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
            if (distance_x >= 520.0f) {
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
        if (distance_x <= 90.0f) {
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
        if (distance_x <= 240.0) {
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
        if (distance_x >= 520.0f) {
            if (PHASE_IN(0, 3))
                CHOOSE_PLAN_FOR((facing == -1) + CPU_PLAN_DASH_FORWARD, 30, 0)
            if (PHASE_IN(4, 5))
                CHOOSE_PLAN_FOR((facing == 1) + CPU_PLAN_DASH_FORWARD, 30, 0)
            WAIT_FOR(30)
        }
        if (!(distance_x >= 240.0))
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
