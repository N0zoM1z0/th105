#include "input/InputButtonIndex.hpp"
#include "battle/spell/Spell.hpp"
#include "characters/aya/AyaInputPolicy.hpp"
#include "battle/collision/CollisionResults.hpp"
#include "battle/WeatherIds.hpp"
#include "characters/FighterCommandBits.hpp"
#include "battle/collision/Collision.hpp"
#include <cmath>
#include "characters/RosterFighters.hpp"
#include "characters/aya/AyaActions.hpp"
#include "characters/InputPolicyMacros.hpp"

using namespace th105;
void Aya::dispatch_input()
{
    short const window = attack_state.sequence_block->input_window_or_clash_rank;
    unsigned const flags = attack_state.collision_frame->state_flags;
    unsigned const allow_attack_input = flags & PatAllowFighterAttackInput;
    unsigned const movement_override = flags & PatFighterMovementInputOverride;
    if (input_ab == 1 && current_action <= FighterSkillActionLast) {
        input_ab = 4;
        rotate_front_spell_sequence_entry_to_back();
        return;
    }
    if (allow_attack_input || movement_override) {
        if (secondary_command_flags >= FIGHTER_ACTION_REQUEST_FIRST &&
            secondary_command_flags < FIGHTER_ACTION_REQUEST_END) {
            set_action(secondary_command_flags);
            reset_input_history(this);
            return;
        }
    }
    if (allow_attack_input || movement_override) {
        if (ON_SURFACE) {
            if (movement_override && window >= 10 && try_high_jump_from_direction())
                return;
            if (try_ground_border_escape())
                return;
            if (try_high_jump_cancel(window, movement_override))
                return;
            if (try_ground_dash(window, movement_override))
                return;
        } else {
            if (try_air_border_escape())
                return;
            int const air_movement_limit =
                (weather == WEATHER_WIND_AND_RAIN) + StandardAirMovementLimit;
            if (try_air_dash_forward(window, movement_override, air_movement_limit, 2))
                return;
            if (try_air_dash_back(window, movement_override, air_movement_limit, 2))
                return;
            if (try_start_flight(window, movement_override, air_movement_limit))
                return;
        }
    }
    if (!allow_attack_input)
        return;
    if (skill_and_card_lock_frames == 0) {
        if (ON_SURFACE) {
            if (((input_bc > 0 && input_bc < 3) ||
                 previous_input.buttons[th105::InputButtonBC] > 0) &&
                can_afford_hand_entry(0)) {
                if (try_use_skill_or_system_card(window))
                    return;
                if (window <= 100 && hand[0].record_id >= FighterSpellCardFirst &&
                    hand[0].record_id <= FighterSpellCardLast && CANCEL_BY_HIT_ALLOWED) {
                    switch (hand[0].record_id) {
                    case AyaCardMomijiSenpuu:
                        dispatch_spell_card_action(AyaSpellMomijiSenpuu, window);
                        return;
                    case AyaCardTensonKourin:
                        dispatch_spell_card_action(AyaSpellTensonKourin, window);
                        return;
                    case AyaCardNingenKinsei:
                        dispatch_spell_card_action(AyaSpellNingenKinsei, window);
                        return;
                    case AyaCardTenguDouKaifuu:
                        dispatch_spell_card_action(AyaSpellTenguDouKaifuu, window);
                        return;
                    case AyaCardGensouFuubi:
                        dispatch_spell_card_action(AyaSpellGensouFuubi, window);
                        return;
                    case AyaCardKamaitachiBailing:
                        dispatch_spell_card_action(AyaSpellKamaitachiBailing, window);
                        return;
                    case AyaCardSarutahikoGuidance:
                        dispatch_spell_card_action(AyaSpellSarutahikoGuidance, window);
                        return;
                    }
                }
            }
            if (spirit >= 200 && CANCEL_BY_HIT_ALLOWED) {
                if (secondary_command_flags & COMMAND_421_C) {
                    if (skill_levels[AyaLevelKamaitachiVeiling] >= 1 &&
                        SKILL_ALLOWED(AyaSkillKamaitachiVeiling, skill_cancel_blocked_3))
                        START_SKILL(AyaSkillKamaitachiVeiling, skill_cancel_blocked_3);
                    if (SKILL_ALLOWED(AyaSkillAnyaNoTsubute + SkillStrong, skill_cancel_blocked_3))
                        START_SKILL(AyaSkillAnyaNoTsubute + SkillStrong, skill_cancel_blocked_3);
                }
                if (secondary_command_flags & COMMAND_421_B) {
                    if (skill_levels[AyaLevelKamaitachiVeiling] >= 1 &&
                        SKILL_ALLOWED(AyaSkillKamaitachiVeiling, skill_cancel_blocked_3))
                        START_SKILL(AyaSkillKamaitachiVeiling, skill_cancel_blocked_3);
                    if (SKILL_ALLOWED(AyaSkillAnyaNoTsubute, skill_cancel_blocked_3))
                        START_SKILL(AyaSkillAnyaNoTsubute, skill_cancel_blocked_3);
                }
                if (secondary_command_flags & COMMAND_236_C) {
                    if (skill_levels[AyaLevelSlot0Form2] >= 1 &&
                        SKILL_ALLOWED(FighterSkillActionFirst + 11, skill_cancel_blocked_0))
                        START_SKILL(FighterSkillActionFirst + 11, skill_cancel_blocked_0);
                    if (skill_levels[AyaLevelReppuusen] >= 1 &&
                        SKILL_ALLOWED(AyaSkillReppuusen + SkillStrong, skill_cancel_blocked_0))
                        START_SKILL(AyaSkillReppuusen + SkillStrong, skill_cancel_blocked_0);
                    if (SKILL_ALLOWED(AyaSkillShippuusen, skill_cancel_blocked_0))
                        START_SKILL(AyaSkillShippuusen, skill_cancel_blocked_0);
                }
                if (secondary_command_flags & COMMAND_236_B) {
                    if (skill_levels[AyaLevelSlot0Form2] >= 1 &&
                        SKILL_ALLOWED(FighterSkillActionFirst + 10, skill_cancel_blocked_0))
                        START_SKILL(FighterSkillActionFirst + 10, skill_cancel_blocked_0);
                    if (skill_levels[AyaLevelReppuusen] >= 1 &&
                        SKILL_ALLOWED(AyaSkillReppuusen, skill_cancel_blocked_0))
                        START_SKILL(AyaSkillReppuusen, skill_cancel_blocked_0);
                    if (SKILL_ALLOWED(AyaSkillShippuusen, skill_cancel_blocked_0))
                        START_SKILL(AyaSkillShippuusen, skill_cancel_blocked_0);
                }
                if (secondary_command_flags & COMMAND_214_C) {
                    if (skill_levels[AyaLevelTenguNameshi] >= 1 &&
                        SKILL_ALLOWED(AyaSkillTenguNameshi, skill_cancel_blocked_1))
                        START_SKILL(AyaSkillTenguNameshi, skill_cancel_blocked_1);
                    if (skill_levels[AyaLevelShissouYuubi] >= 1 &&
                        SKILL_ALLOWED(AyaSkillShissouYuubi + SkillStrong, skill_cancel_blocked_1))
                        START_SKILL(AyaSkillShissouYuubi + SkillStrong, skill_cancel_blocked_1);
                    if (SKILL_ALLOWED(AyaSkillShissoufuubi + SkillStrong, skill_cancel_blocked_1))
                        START_SKILL(AyaSkillShissoufuubi + SkillStrong, skill_cancel_blocked_1);
                }
                if (secondary_command_flags & COMMAND_214_B) {
                    if (skill_levels[AyaLevelTenguNameshi] >= 1 &&
                        SKILL_ALLOWED(AyaSkillTenguNameshi, skill_cancel_blocked_1))
                        START_SKILL(AyaSkillTenguNameshi, skill_cancel_blocked_1);
                    if (skill_levels[AyaLevelShissouYuubi] >= 1 &&
                        SKILL_ALLOWED(AyaSkillShissouYuubi, skill_cancel_blocked_1))
                        START_SKILL(AyaSkillShissouYuubi, skill_cancel_blocked_1);
                    if (SKILL_ALLOWED(AyaSkillShissoufuubi, skill_cancel_blocked_1))
                        START_SKILL(AyaSkillShissoufuubi, skill_cancel_blocked_1);
                }
                if (secondary_command_flags & COMMAND_2N2_C) {
                    if (skill_levels[AyaLevelTenguDrum] >= 1 &&
                        SKILL_ALLOWED(AyaSkillTenguDrum + SkillStrong, skill_cancel_blocked_2))
                        START_SKILL(AyaSkillTenguDrum + SkillStrong, skill_cancel_blocked_2);
                }
                if (secondary_command_flags & COMMAND_2N2_B) {
                    if (skill_levels[AyaLevelTenguDrum] >= 1 &&
                        SKILL_ALLOWED(AyaSkillTenguDrum, skill_cancel_blocked_2))
                        START_SKILL(AyaSkillTenguDrum, skill_cancel_blocked_2);
                }
            }
        } else {
            if (((input_bc > 0 && input_bc < 3) ||
                 previous_input.buttons[th105::InputButtonBC] > 0) &&
                can_afford_hand_entry(0) && window <= 100 &&
                hand[0].record_id >= FighterSpellCardFirst &&
                hand[0].record_id <= FighterSpellCardLast && CANCEL_BY_HIT_ALLOWED) {
                switch (hand[0].record_id) {
                case AyaCardTenguMacroburst:
                    dispatch_spell_card_action(AyaSpellTenguMacroburst, window);
                    return;
                case AyaCardKamaitachiBailing:
                    dispatch_spell_card_action(AyaSpellKamaitachiBailing + SpellAirborne, window);
                    return;
                case AyaCardSarutahikoGuidance:
                    dispatch_spell_card_action(AyaSpellSarutahikoGuidance + SpellAirborne, window);
                    return;
                }
            }
            if (spirit >= 200 && CANCEL_BY_HIT_ALLOWED) {
                if (secondary_command_flags & COMMAND_421_C) {
                    if (skill_levels[AyaLevelKamaitachiVeiling] >= 1 &&
                        SKILL_ALLOWED(AyaSkillKamaitachiVeiling + SkillAirborne,
                                      skill_cancel_blocked_3))
                        START_SKILL(AyaSkillKamaitachiVeiling + SkillAirborne,
                                    skill_cancel_blocked_3);
                }
                if (secondary_command_flags & COMMAND_421_B) {
                    if (skill_levels[AyaLevelKamaitachiVeiling] >= 1 &&
                        SKILL_ALLOWED(AyaSkillKamaitachiVeiling + SkillAirborne,
                                      skill_cancel_blocked_2))
                        START_SKILL(AyaSkillKamaitachiVeiling + SkillAirborne,
                                    skill_cancel_blocked_3);
                }
                if (secondary_command_flags & COMMAND_236_C) {
                    if (skill_levels[AyaLevelReppuusen] >= 1 &&
                        SKILL_ALLOWED(AyaSkillReppuusen + SkillAirborneStrong,
                                      skill_cancel_blocked_0))
                        START_SKILL(AyaSkillReppuusen + SkillAirborneStrong,
                                    skill_cancel_blocked_0);
                    if (SKILL_ALLOWED(AyaSkillShippuusen + SkillAirborne, skill_cancel_blocked_0))
                        START_SKILL(AyaSkillShippuusen + SkillAirborne, skill_cancel_blocked_0);
                }
                if (secondary_command_flags & COMMAND_236_B) {
                    if (skill_levels[AyaLevelReppuusen] >= 1 &&
                        SKILL_ALLOWED(AyaSkillReppuusen + SkillAirborne, skill_cancel_blocked_0))
                        START_SKILL(AyaSkillReppuusen + SkillAirborne, skill_cancel_blocked_0);
                    if (SKILL_ALLOWED(AyaSkillShippuusen + SkillAirborne, skill_cancel_blocked_0))
                        START_SKILL(AyaSkillShippuusen + SkillAirborne, skill_cancel_blocked_0);
                }
                if (secondary_command_flags & COMMAND_214_C) {
                    if (skill_levels[AyaLevelTenguNameshi] >= 1 &&
                        SKILL_ALLOWED(AyaSkillTenguNameshi + SkillAirborne, skill_cancel_blocked_1))
                        START_SKILL(AyaSkillTenguNameshi + SkillAirborne, skill_cancel_blocked_1);
                    if (skill_levels[AyaLevelShissouYuubi] >= 1 &&
                        SKILL_ALLOWED(AyaSkillShissouYuubi + SkillAirborneStrong,
                                      skill_cancel_blocked_1))
                        START_SKILL(AyaSkillShissouYuubi + SkillAirborneStrong,
                                    skill_cancel_blocked_1);
                    if (skill_levels[AyaLevelShissouYuubi] == 0 &&
                        skill_levels[AyaLevelTenguNameshi] == 0 &&
                        SKILL_ALLOWED(AyaSkillShissoufuubi + SkillAirborneStrong,
                                      skill_cancel_blocked_1))
                        START_SKILL(AyaSkillShissoufuubi + SkillAirborneStrong,
                                    skill_cancel_blocked_1);
                }
                if (secondary_command_flags & COMMAND_214_B) {
                    if (skill_levels[AyaLevelTenguNameshi] >= 1 &&
                        SKILL_ALLOWED(AyaSkillTenguNameshi + SkillAirborne, skill_cancel_blocked_1))
                        START_SKILL(AyaSkillTenguNameshi + SkillAirborne, skill_cancel_blocked_1);
                    if (skill_levels[AyaLevelShissouYuubi] >= 1 &&
                        SKILL_ALLOWED(AyaSkillShissouYuubi + SkillAirborne, skill_cancel_blocked_1))
                        START_SKILL(AyaSkillShissouYuubi + SkillAirborne, skill_cancel_blocked_1);
                    if (skill_levels[AyaLevelShissouYuubi] == 0 &&
                        skill_levels[AyaLevelTenguNameshi] == 0 &&
                        SKILL_ALLOWED(AyaSkillShissoufuubi + SkillAirborne, skill_cancel_blocked_1))
                        START_SKILL(AyaSkillShissoufuubi + SkillAirborne, skill_cancel_blocked_1);
                }
                if (secondary_command_flags & COMMAND_2N2_C) {
                    if (skill_levels[AyaLevelTenguDrum] >= 1 &&
                        SKILL_ALLOWED(AyaSkillTenguDrum + SkillAirborneStrong,
                                      skill_cancel_blocked_2))
                        START_SKILL(AyaSkillTenguDrum + SkillAirborneStrong,
                                    skill_cancel_blocked_2);
                    if (skill_levels[AyaLevelTenguDownburst] >= 1 &&
                        SKILL_ALLOWED(AyaSkillTenguDownburst + SkillStrong, skill_cancel_blocked_2))
                        START_SKILL(AyaSkillTenguDownburst + SkillStrong, skill_cancel_blocked_2);
                    if (position_y <= 480.0 &&
                        SKILL_ALLOWED(AyaSkillTenguTachiTsumuji, skill_cancel_blocked_2))
                        START_SKILL(AyaSkillTenguTachiTsumuji, skill_cancel_blocked_2);
                }
                if (secondary_command_flags & COMMAND_2N2_B) {
                    if (skill_levels[AyaLevelTenguDrum] >= 1 &&
                        SKILL_ALLOWED(AyaSkillTenguDrum + SkillAirborne, skill_cancel_blocked_2))
                        START_SKILL(AyaSkillTenguDrum + SkillAirborne, skill_cancel_blocked_2);
                    if (skill_levels[AyaLevelTenguDownburst] >= 1 &&
                        SKILL_ALLOWED(AyaSkillTenguDownburst, skill_cancel_blocked_2))
                        START_SKILL(AyaSkillTenguDownburst, skill_cancel_blocked_2);
                    if (position_y <= 480.0 &&
                        SKILL_ALLOWED(AyaSkillTenguTachiTsumuji, skill_cancel_blocked_2))
                        START_SKILL(AyaSkillTenguTachiTsumuji, skill_cancel_blocked_2);
                }
            }
        }
    }

    if (weather != WEATHER_SPRING_HAZE && ((released_a > 0 && released_a < 3) || input_a == 2 ||
                                           previous_input.buttons[th105::InputButtonA] > 0)) {
        if (ON_SURFACE) {
            if (current_action == FighterGroundDashForward && input_vertical == 0 && FORWARD_HELD &&
                window <= lookup_command_gate_value(FighterDashAttackA))
                START_ACTION(FighterDashAttackA);
            if (CANCEL_BY_HIT_ALLOWED) {
                if (DOWN_HELD && FORWARD_HELD &&
                    window <= lookup_command_gate_value(FighterAttack3A))
                    START_ACTION(FighterAttack3A);
                if (DOWN_HELD && (window <= lookup_command_gate_value(FighterAttack2A) ||
                                  current_action == FighterAttack2A))
                    START_ACTION(FighterAttack2A);
                if (input_vertical == 0 && FORWARD_HELD &&
                    window <= lookup_command_gate_value(FighterAttack6A))
                    START_ACTION(FighterAttack6A);
            }
            if (attack_state.collision_result != 0 &&
                attack_state.collision_result != th105::CollisionReversalContact) {
                if (current_action == FighterAttackAAA)
                    START_ACTION(FighterAttackAAAA);
                if (current_action == FighterAttackAA)
                    START_ACTION(FighterAttackAAA);
                if (current_action == FighterAttackA)
                    START_ACTION(FighterAttackAA);
            }
            float const delta = position_x - attack_state.opponent->position_x;
            float const distance = std::fabs(delta);
            if (distance > 90.0f && window <= lookup_command_gate_value(FighterAttackFarA) &&
                CANCEL_BY_HIT_ALLOWED)
                START_ACTION(FighterAttackFarA);
            if (window <= lookup_command_gate_value(FighterAttackA) && CANCEL_BY_HIT_ALLOWED)
                START_ACTION(FighterAttackA);
        } else {
            if (CANCEL_BY_HIT_ALLOWED) {
                if ((input_vertical < 0 || previous_input.vertical < 0) && input_horizontal == 0 &&
                    window <= lookup_command_gate_value(FighterAirAttack8A))
                    START_ACTION(FighterAirAttack8A);
                if (DOWN_HELD && window <= lookup_command_gate_value(FighterAirAttack2A))
                    START_ACTION(FighterAirAttack2A);
                if (input_vertical == 0 && FORWARD_HELD &&
                    window <= lookup_command_gate_value(FighterAirAttack6A))
                    START_ACTION(FighterAirAttack6A);
                if (window <= lookup_command_gate_value(FighterAirAttackA) && CANCEL_BY_HIT_ALLOWED)
                    START_ACTION(FighterAirAttackA);
            }
        }
    }
    if ((released_b > 0 && released_b < 3) || input_b == 2 ||
        previous_input.buttons[th105::InputButtonB] > 0) {
        if (ON_SURFACE) {
            if (current_action == FighterGroundDashForward && weather != WEATHER_SPRING_HAZE &&
                input_vertical == 0 && FORWARD_HELD)
                START_ACTION(FighterDashShotB);
            if (CANCEL_BY_HIT_ALLOWED) {
                if (DOWN_HELD && FORWARD_HELD && spirit >= 200 &&
                    window <= lookup_command_gate_value(FighterShot2B))
                    START_ACTION(FighterShot2B);
                if (DOWN_HELD && spirit >= 200 &&
                    window <= lookup_command_gate_value(FighterShot2B))
                    START_ACTION(FighterShot2B);
                if (input_vertical == 0 && FORWARD_HELD) {
                    if (spirit < 200)
                        goto group6fc;
                    if (window <= lookup_command_gate_value(FighterShot6B))
                        START_ACTION(FighterShot6B);
                }
                if (spirit >= 200 && window <= lookup_command_gate_value(FighterShotB) &&
                    CANCEL_BY_HIT_ALLOWED)
                    START_ACTION(FighterShotB);
            }
        } else {
            if (CANCEL_BY_HIT_ALLOWED) {
                if (DOWN_HELD) {
                    if (spirit < 200)
                        goto group6fc;
                    if (window <= lookup_command_gate_value(FighterAirShot2B))
                        START_ACTION(FighterAirShot2B);
                }
                if (spirit >= 200 && window <= lookup_command_gate_value(FighterAirShotB) &&
                    CANCEL_BY_HIT_ALLOWED)
                    START_ACTION(FighterAirShotB);
            }
        }
    }
group6fc:
    if ((released_c > 0 && released_c < 3) || input_c == 2 ||
        previous_input.buttons[th105::InputButtonC] > 0) {
        if (ON_SURFACE) {
            if (current_action == FighterGroundDashForward && weather != WEATHER_SPRING_HAZE &&
                input_vertical == 0 && FORWARD_HELD &&
                window <= lookup_command_gate_value(FighterDashShotC))
                START_ACTION(FighterDashShotC);
            if (!CANCEL_BY_HIT_ALLOWED)
                return;
            if (DOWN_HELD && FORWARD_HELD && spirit >= 200 &&
                window <= lookup_command_gate_value(FighterShot2C))
                START_ACTION(FighterShot2C);
            if (DOWN_HELD && spirit >= 200 && window <= lookup_command_gate_value(FighterShot2C))
                START_ACTION(FighterShot2C);
            if (input_vertical == 0 && FORWARD_HELD) {
                if (spirit < 200)
                    return;
                if (window <= lookup_command_gate_value(FighterShot6C))
                    START_ACTION(FighterShot6C);
            }
            if (spirit >= 200 && window <= lookup_command_gate_value(FighterShotC) &&
                CANCEL_BY_HIT_ALLOWED)
                START_ACTION(FighterShotC);
        } else {
            if (!CANCEL_BY_HIT_ALLOWED)
                return;
            if (DOWN_HELD && FORWARD_HELD && spirit >= 200 &&
                window <= lookup_command_gate_value(FighterAirShot2C))
                START_ACTION(FighterAirShot2C);
            if (DOWN_HELD && spirit >= 200 && window <= lookup_command_gate_value(FighterAirShot2C))
                START_ACTION(FighterAirShot2C);
            if (input_vertical == 0 && FORWARD_HELD) {
                if (spirit < 200)
                    return;
                if (window <= lookup_command_gate_value(FighterAirShot6C))
                    START_ACTION(FighterAirShot6C);
            }
            if (spirit >= 200 && window <= lookup_command_gate_value(FighterAirShotC) &&
                CANCEL_BY_HIT_ALLOWED)
                START_ACTION(FighterAirShotC);
        }
    }
}
