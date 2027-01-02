#include "battle/effects/EffectIds.hpp"
#include "audio/SystemSounds.hpp"
#include "characters/FighterCommandBits.hpp"
#include "PatchouliActionInitialization.hpp"
#include "battle/collision/CollisionResults.hpp"
#include "battle/spell/Spell.hpp"
#include <deque>
#include "characters/RosterFighters.hpp"
#include "characters/patchouli/PatchouliPlus.hpp"
#include "battle/collision/OutcomeRandom.hpp"

using namespace th105;

ElementChain th105::g_element_chains[2];
signed char th105::g_shot_elements[2];

void th105::begin_element_action(Patchouli &patchouli)
{
    short const action = patchouli.current_action;
    if (action >= FighterShotB && action <= FighterDashShotC)
        g_shot_elements[patchouli.player_index] = selector_random_roll(ElementCount);
    if (skill_element(action) != ElementNone)
        g_element_chains[patchouli.player_index].add(skill_element(action));
}

// 0x0051D650: starting state of each action (velocity, hit state, timers).
void Patchouli::finalize_action()
{
    begin_element_action(*this);
    switch (current_action) {
    case FighterWalkForward:
        velocity_x = 4.0f;
        return;

    case FighterWalkBackward:
        velocity_x = -4.0f;
        return;

    case FighterGetUpForward:
        velocity_x = 11.0f;
        return;

    case FighterGetUpBack:
        velocity_x = -11.0f;
        return;

    case FighterFlight:
        reset_transform();
        velocity_x = 0;
        count_3 = 0;
        velocity_y = 0;
        acceleration_y = 0.6f;
        speed_0 = 9.0f;
        work_float_4 = 0;
        return;

    case FighterAttackA:
    case FighterAttackFarA:
        if (carry_dash_momentum == 0) {
            zero_velocity_acceleration();
        }
        attack_state.collision_result = 0;
        attack_state.remaining_hits = 1;
        button_held = 1;
        return;

    case FighterAttack6A:
        if (carry_dash_momentum == 0) {
            zero_velocity_acceleration();
        }
        attack_state.collision_result = 0;
        carry_dash_momentum = 0;
        attack_state.remaining_hits = 1;
        button_held = 1;
        return;

    case FighterAttack2A:
    case FighterAttackAAA:
    case FighterAttackAAAA:
        if (carry_dash_momentum == 0) {
            zero_velocity_acceleration();
        }
        attack_state.collision_result = 0;
        attack_state.remaining_hits = 1;
        return;

    case FighterAttack3A:
        carry_dash_momentum = 0;
        attack_state.remaining_hits = 1;
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        button_held = 1;
        return;

    case FighterDashAttackA:
        carry_dash_momentum = 0;
        velocity_x = 10.0f;
        attack_state.collision_result = 0;
        attack_state.remaining_hits = 1;
        return;

    case FighterAirAttackA:
        count_0 = 0;
        attack_state.collision_result = 0;
        attack_state.remaining_hits = 3;
        return;

    case FighterAirAttack6A:
        attack_state.remaining_hits = 1;
        attack_state.collision_result = 0;
        velocity_x *= 0.2f;
        velocity_y *= 0.2f;
        button_held = 1;
        acceleration_y = 0;
        return;

    case FighterAirAttack2A:
        attack_state.remaining_hits = 1;
        attack_state.collision_result = 0;
        button_held = 1;
        return;

    case FighterAirAttack8A:
        attack_state.remaining_hits = 0;
        attack_state.collision_result = 0;
        button_held = 1;
        return;

    case FighterAirDiveAttack:
        velocity_x = 0;
        count_0 = 0;
        velocity_y = 0;
        attack_state.collision_result = 0;
        attack_state.remaining_hits = 99;
        acceleration_y = 0.5f;
        return;

    case FighterAttackAA:
        count_0 = 0;
        zero_velocity_acceleration();
        carry_dash_momentum = 0;
        attack_state.collision_result = 0;
        attack_state.remaining_hits = 3;
        return;

    case FighterShotB:
    case FighterShot6B:
    case FighterShot2B:
    case FighterShot4B:
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_3 = 0;
        button_held = 1;
        return;

    case FighterAirShotB:
    case FighterAirShot2B:
    case FighterAirShot4B:
    case FighterAirShot6C:
        attack_state.collision_result = 0;
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_3 = 0;
        button_held = 1;
        acceleration_y = 0;
        velocity_x *= 0.2f;
        velocity_y *= 0.2f;
        return;

    case FighterDashShotB:
        velocity_y = 0;
        count_0 = 0;
        carry_dash_momentum = 0;
        velocity_x = 10.0f;
        attack_state.collision_result = 0;
        attack_state.remaining_hits = 3;
        acceleration_y = 0;
        return;

    case FighterShotC:
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_3 = 0;
        work_short_4 = 0;
        button_held = 1;
        return;

    case FighterShot6C:
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        count_0 = 0;
        work_short_1 = 0;
        button_held = 1;
        return;

    case FighterShot2C:
        attack_state.collision_result = CollisionHitConfirm;
        zero_velocity_acceleration();
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_3 = 0;
        work_short_4 = 0;
        return;

    case FighterAirShotC:
        acceleration_y = 0;
        attack_state.collision_result = 0;
        velocity_x *= 0.2f;
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_3 = 0;
        work_short_4 = 0;
        button_held = 1;
        velocity_y *= 0.2f;
        return;

    case FighterAirShot2C:
        attack_state.collision_result = 0;
        work_short_4 = 0;
        attack_state.remaining_hits = 1;
        return;

    case FighterDashShotC:
        velocity_x = 8.5f;
        if (carry_dash_momentum == 0) {
            zero_velocity_acceleration();
        }
        attack_state.collision_result = 0;
        attack_state.remaining_hits = 1;
        return;

    case PatchouliSkillSummerRed:
    case PatchouliSkillSummerRed + SkillStrong:
    case PatchouliSkillSummerRed + SkillAirborne:
    case PatchouliSkillSummerRed + SkillAirborneStrong:
        button_held = 1;
        attack_state.skill_index = PatchouliLevelSummerRed;
        zero_velocity_acceleration();
        carry_dash_momentum = 0;
        attack_state.collision_result = CollisionHitConfirm;
        return;

    case PatchouliSkillSummerFlame:
    case PatchouliSkillSummerFlame + SkillStrong:
        attack_state.skill_index = PatchouliLevelSummerFlame;
        button_held = 1;
        zero_velocity_acceleration();
        carry_dash_momentum = 0;
        work_short_0 = 0;
        attack_state.collision_result = CollisionHitConfirm;
        return;

    case PatchouliSkillWinterElement:
    case PatchouliSkillWinterElement + SkillStrong:
        attack_state.skill_index = PatchouliLevelWinterElement;
        zero_velocity_acceleration();
        carry_dash_momentum = 0;
        work_short_0 = 0;
        attack_state.collision_result = CollisionHitConfirm;
        return;

    case PatchouliSkillCondensedBubble:
    case PatchouliSkillCondensedBubble + SkillStrong:
        attack_state.skill_index = PatchouliLevelCondensedBubble;
        zero_velocity_acceleration();
        attack_state.remaining_hits = 0;
        attack_state.collision_result = 0;
        carry_dash_momentum = 0;
        work_short_0 = 0;
        return;

    case PatchouliSkillSpringWind:
    case PatchouliSkillSpringWind + SkillStrong:
        attack_state.skill_index = PatchouliLevelSpringWind;
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_3 = 0;
        work_short_4 = 0;
        button_held = 0;
        return;

    case PatchouliSkillSpringWind + SkillAirborne:
        attack_state.collision_result = 0;
        button_held = 0;
        attack_state.skill_index = PatchouliLevelSpringWind;
        attack_state.remaining_hits = 1;
        return;

    case PatchouliSkillFlashOfSpring:
    case PatchouliSkillFlashOfSpring + SkillStrong:
        attack_state.skill_index = PatchouliLevelCondensedBubble;
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        button_held = 1;
        return;

    case PatchouliSkillAutumnEdge:
    case PatchouliSkillAutumnEdge + SkillStrong:
        attack_state.skill_index = PatchouliLevelAutumnEdge;
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        work_short_0 = 0;
        work_float_2 = 0;
        work_short_1 = 0;
        button_held = 1;
        return;

    case PatchouliSkillAutumnBlade:
    case PatchouliSkillAutumnBlade + SkillStrong:
        attack_state.skill_index = PatchouliLevelAutumnBlade;
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        button_held = 1;
        return;

    case PatchouliSkillAutumnBlade + SkillAirborne:
    case PatchouliSkillAutumnBlade + SkillAirborneStrong:
        attack_state.skill_index = PatchouliLevelAutumnBlade;
        attack_state.collision_result = 0;
        button_held = 1;
        acceleration_y = 0;
        velocity_x *= 0.2f;
        velocity_y *= 0.2f;
        return;

    case PatchouliSkillDoyouSpear:
    case PatchouliSkillDoyouSpear + SkillStrong:
        attack_state.skill_index = PatchouliLevelDoyouSpear;
        attack_state.collision_result = CollisionHitConfirm;
        zero_velocity_acceleration();
        work_short_0 = 0;
        work_float_2 = 0;
        work_short_1 = 0;
        button_held = 1;
        return;

    case PatchouliSkillEmeraldCity:
    case PatchouliSkillEmeraldCity + SkillStrong:
        attack_state.skill_index = PatchouliLevelSlot0Form2;
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        button_held = 1;
        return;

    case PatchouliSpellStElmoPillar:
    case PatchouliSpellSilentSelene:
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        return;

    case PatchouliSpellNoachianDeluge:
    case PatchouliSpellNoachianDeluge + SpellAirborne:
        work_short_0 = 0;
        spread_0 = 10.0f;
        work_short_1 = 0;
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        return;

    case PatchouliSpellElementalHarvester:
        count_0 = 0;
        attack_state.collision_result = 0;
        attack_state.remaining_hits = 99;
        zero_velocity_acceleration();
        return;

    case PatchouliSpellRoyalFlare:
        work_short_0 = 0;
        work_short_1 = 0;
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        return;

    case PatchouliStonesShort:
    case PatchouliStonesLong:
    case CAST_ELEMENT_ORBS:
    case PatchouliSpellJellyfishPrincess:
        zero_velocity_acceleration();
        attack_state.collision_result = 0;
        carry_dash_momentum = 0;
        return;

    case PatchouliSpellSatelliteHimawari:
        zero_velocity_acceleration();
        carry_dash_momentum = 0;
        return;

    case PatchouliSpellPhotosynthesis:
        attack_state.collision_result = CollisionHitConfirm;
        zero_velocity_acceleration();
        return;

    case PatchouliSpellUnlisted212:
    case PatchouliSpellUnlisted215:
        attack_state.collision_result = CollisionHitConfirm;
        zero_velocity_acceleration();
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_3 = 0;
        work_short_4 = 0;
        button_held = 1;
        return;

    case PatchouliSpellUnlisted213:
        attack_state.collision_result = 0;
        button_held = 1;
        return;

    case FIGHTER_USE_SKILL_CARD: {
        emit_effect(CommonEffectCardUse, position_x, position_y + 100.0, facing, 1);
        work_short_0 = 0;
        work_short_1 = 0;
        card_4 = hand[0].record_id;
        attack_state.collision_result = CollisionHitConfirm;
        zero_velocity_acceleration();
        const int card = card_4;
        switch (card) {
        case SKILL_CARD_FIRST_ID:
            if (++learned_skill_levels[PatchouliLevelSummerRed] == 0) {
                learned_skill_levels[PatchouliLevelSummerRed] = 1;
            }
            if (learned_skill_levels[PatchouliLevelSummerRed] >= 5) {
                learned_skill_levels[PatchouliLevelSummerRed] = 4;
            }
            learned_skill_levels[PatchouliLevelSummerFlame] = -1;
            learned_skill_levels[10] = -1;
            break;

        case SKILL_CARD_FIRST_ID + 1:
            if (++learned_skill_levels[PatchouliLevelWinterElement] == 0) {
                learned_skill_levels[PatchouliLevelWinterElement] = 1;
            }
            if (learned_skill_levels[PatchouliLevelWinterElement] >= 5) {
                learned_skill_levels[PatchouliLevelWinterElement] = 4;
            }
            learned_skill_levels[PatchouliLevelCondensedBubble] = -1;
            learned_skill_levels[11] = -1;
            break;

        case SKILL_CARD_FIRST_ID + 2:
            if (++learned_skill_levels[PatchouliLevelSpringWind] == 0) {
                learned_skill_levels[PatchouliLevelSpringWind] = 1;
            }
            if (learned_skill_levels[PatchouliLevelSpringWind] >= 5) {
                learned_skill_levels[PatchouliLevelSpringWind] = 4;
            }
            learned_skill_levels[PatchouliLevelFlashOfSpring] = -1;
            learned_skill_levels[12] = -1;
            break;

        case SKILL_CARD_FIRST_ID + 3:
            if (++learned_skill_levels[PatchouliLevelAutumnEdge] == 0) {
                learned_skill_levels[PatchouliLevelAutumnEdge] = 1;
            }
            if (learned_skill_levels[PatchouliLevelAutumnEdge] >= 5) {
                learned_skill_levels[PatchouliLevelAutumnEdge] = 4;
            }
            learned_skill_levels[PatchouliLevelAutumnBlade] = -1;
            learned_skill_levels[13] = -1;
            break;

        case SKILL_CARD_FIRST_ID + 4:
            if (++learned_skill_levels[PatchouliLevelDoyouSpear] == 0) {
                learned_skill_levels[PatchouliLevelDoyouSpear] = 1;
            }
            if (learned_skill_levels[PatchouliLevelDoyouSpear] >= 5) {
                learned_skill_levels[PatchouliLevelDoyouSpear] = 4;
            }
            learned_skill_levels[14] = -1;
            learned_skill_levels[PatchouliLevelEmeraldCity] = -1;
            break;

        case SKILL_CARD_FIRST_ID + 5:
            if (++learned_skill_levels[PatchouliLevelSummerFlame] == 0) {
                learned_skill_levels[PatchouliLevelSummerFlame] = 1;
            }
            if (learned_skill_levels[PatchouliLevelSummerFlame] >= 5) {
                learned_skill_levels[PatchouliLevelSummerFlame] = 4;
            }
            learned_skill_levels[PatchouliLevelSummerRed] = -1;
            learned_skill_levels[10] = -1;
            break;

        case SKILL_CARD_FIRST_ID + 6:
            if (++learned_skill_levels[PatchouliLevelCondensedBubble] == 0) {
                learned_skill_levels[PatchouliLevelCondensedBubble] = 1;
            }
            if (learned_skill_levels[PatchouliLevelCondensedBubble] >= 5) {
                learned_skill_levels[PatchouliLevelCondensedBubble] = 4;
            }
            learned_skill_levels[PatchouliLevelWinterElement] = -1;
            learned_skill_levels[11] = -1;
            break;

        case SKILL_CARD_FIRST_ID + 7:
            if (++learned_skill_levels[PatchouliLevelFlashOfSpring] == 0) {
                learned_skill_levels[PatchouliLevelFlashOfSpring] = 1;
            }
            if (learned_skill_levels[PatchouliLevelFlashOfSpring] >= 5) {
                learned_skill_levels[PatchouliLevelFlashOfSpring] = 4;
            }
            learned_skill_levels[PatchouliLevelSpringWind] = -1;
            learned_skill_levels[12] = -1;
            break;

        case SKILL_CARD_FIRST_ID + 8:
            if (++learned_skill_levels[PatchouliLevelAutumnBlade] == 0) {
                learned_skill_levels[PatchouliLevelAutumnBlade] = 1;
            }
            if (learned_skill_levels[PatchouliLevelAutumnBlade] >= 5) {
                learned_skill_levels[PatchouliLevelAutumnBlade] = 4;
            }
            learned_skill_levels[PatchouliLevelAutumnEdge] = -1;
            learned_skill_levels[13] = -1;
            break;

        case SKILL_CARD_FIRST_ID + 9:
            if (++learned_skill_levels[PatchouliLevelEmeraldCity] == 0) {
                learned_skill_levels[PatchouliLevelEmeraldCity] = 1;
            }
            if (learned_skill_levels[PatchouliLevelEmeraldCity] >= 5) {
                learned_skill_levels[PatchouliLevelEmeraldCity] = 4;
            }
            learned_skill_levels[PatchouliLevelDoyouSpear] = -1;
            learned_skill_levels[14] = -1;
            break;

        case SKILL_CARD_FIRST_ID + 10:
            if (++learned_skill_levels[10] == 0) {
                learned_skill_levels[10] = 1;
            }
            if (learned_skill_levels[10] >= 5) {
                learned_skill_levels[10] = 4;
            }
            learned_skill_levels[PatchouliLevelSummerRed] = -1;
            learned_skill_levels[PatchouliLevelSummerFlame] = -1;
            break;

        case SKILL_CARD_FIRST_ID + 11:
            if (++learned_skill_levels[11] == 0) {
                learned_skill_levels[11] = 1;
            }
            if (learned_skill_levels[11] >= 5) {
                learned_skill_levels[11] = 4;
            }
            learned_skill_levels[PatchouliLevelWinterElement] = -1;
            learned_skill_levels[PatchouliLevelCondensedBubble] = -1;
            break;

        case SKILL_CARD_FIRST_ID + 12:
            if (++learned_skill_levels[12] == 0) {
                learned_skill_levels[12] = 1;
            }
            if (learned_skill_levels[12] >= 5) {
                learned_skill_levels[12] = 4;
            }
            learned_skill_levels[PatchouliLevelSpringWind] = -1;
            learned_skill_levels[PatchouliLevelFlashOfSpring] = -1;
            break;

        case SKILL_CARD_FIRST_ID + 13:
            if (++learned_skill_levels[13] == 0) {
                learned_skill_levels[13] = 1;
            }
            if (learned_skill_levels[13] >= 5) {
                learned_skill_levels[13] = 4;
            }
            learned_skill_levels[PatchouliLevelAutumnEdge] = -1;
            learned_skill_levels[PatchouliLevelAutumnBlade] = -1;
            break;

        case SKILL_CARD_FIRST_ID + 14:
            if (++learned_skill_levels[14] == 0) {
                learned_skill_levels[14] = 1;
            }
            if (learned_skill_levels[14] >= 5) {
                learned_skill_levels[14] = 4;
            }
            learned_skill_levels[PatchouliLevelDoyouSpear] = -1;
            learned_skill_levels[PatchouliLevelEmeraldCity] = -1;
            break;
        }
        emit_effect(skill_card_activation_effect(card), position_x, position_y, 1, 1);
        use_hand_card(0, 1, 60);
        return;
    }

    case FighterStoryIdle:
        return;

    case FighterStoryJump:
    case FighterStoryJumpForward:
    case FighterStoryJumpBack:
        if (carry_dash_momentum == 0) {
            zero_velocity_acceleration();
        }
        return;

    case FighterStoryFall:
    case FighterStoryDashForward:
        zero_velocity_acceleration();
        return;

    case FighterStoryWalkForward:
        velocity_x = 6.0f;
        return;

    case FighterStoryWalkBackward:
        velocity_x = -6.0f;
        return;

    case FighterStoryDashBack:
        velocity_x = 0;
        work_short_0 = 0;
        return;

    case FighterStoryLand:
        work_short_0 = 0;
        return;

    case PatchouliAkibaSummerPattern:
        zero_velocity_acceleration();
        work_float_1 = 0;
        return;

    case PatchouliJellyfishPrincessPatternA: {
        const double y = position_y;
        if (stage_surface_height_at_x(this) >= y) {
            zero_velocity_acceleration();
        }
        return;
    }

    case PatchouliJellyfishPrincessPatternB: {
        const double y = position_y;
        if (stage_surface_height_at_x(this) >= y) {
            zero_velocity_acceleration();
        }
        return;
    }

    case PatchouliSunshineReflectorPattern:
        zero_velocity_acceleration();
        story_spell_result_eligible = 1;
        set_story_card_banner(-1);
        show_spell_background(2, -1);
        restore_health_to_max();
        control_step = 0;
        control_phase = 1;
        cpu_input_plan = CPU_PLAN_UNSELECTED;
        control_delay = 0;
        cpu_combo_roll = 0;
        play_shared_sound(SystemSoundSpellDeclare);
        return;

    case FighterStoryEntrance:
        zero_velocity_acceleration();
        acceleration_y = 0.4f;
        work_short_0 = 0;
        return;

    case FighterStoryAltEntrance:
        zero_velocity_acceleration();
        acceleration_y = 0.4f;
        work_short_0 = 0;
        return;

    default:
        initialize_common_action_entry();
        return;
    }
}
