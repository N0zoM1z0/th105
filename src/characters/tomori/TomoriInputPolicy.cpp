#include "battle/WeatherIds.hpp"
#include "battle/collision/Collision.hpp"
#include "battle/collision/CollisionResults.hpp"
#include "battle/collision/OutcomeRandom.hpp"
#include "battle/spell/Spell.hpp"
#include "characters/FighterCommandBits.hpp"
#include "characters/InputPolicyMacros.hpp"
#include "characters/RosterFighters.hpp"
#include "characters/tomori/Tomori.hpp"
#include "input/InputButtonIndex.hpp"

#include <cmath>

using namespace th105;

namespace {

enum { SkillCost = 200 };

struct SkillInput {
    unsigned light, heavy; // COMMAND_ bits
    short ground, air;     // 0 when it has no such version
    unsigned char slot;    // which skill_cancel_blocked_ it takes
};

SkillInput const SkillInputs[] = {
    {COMMAND_623_B, COMMAND_623_C, TomoriBird, TomoriAirBird, 1},
    {COMMAND_236_B, COMMAND_236_C, TomoriFox, 0, 0},
    {COMMAND_214_B, COMMAND_214_C, TomoriSetLamp, TomoriAirSetLamp, 3},
    {COMMAND_2N2_B, COMMAND_2N2_C, TomoriSwap, TomoriAirSwap, 2},
};

} // namespace

void Tomori::choose_input_action()
{
    short const window = attack_state.sequence_block->input_window_or_clash_rank;
    unsigned const flags = attack_state.collision_frame->state_flags;
    unsigned const allow_attack_input = flags & PatAllowFighterAttackInput;
    unsigned const movement_override = flags & PatFighterMovementInputOverride;
    short const requested = requested_action;
    requested_action = 0;
    if (input_ab == 1 && current_action <= FighterSkillActionLast) {
        input_ab = 4;
        rotate_hand();
        return;
    }
    // Back, down, back is the needle and not a double tap for a back dash.
    if (input_binding && match_command("424", 3, 18))
        primary_command_flags &= ~(COMMAND_DOUBLE_TAP_LEFT | COMMAND_DOUBLE_TAP_RIGHT);
    if (allow_attack_input || movement_override) {
        if (secondary_command_flags >= FIGHTER_ACTION_REQUEST_FIRST &&
            secondary_command_flags < FIGHTER_ACTION_REQUEST_END) {
            set_action(secondary_command_flags);
            reset_input_history(this);
            return;
        }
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

    bool const grounded = ON_SURFACE;
    if (skill_and_card_lock_frames == 0) {
        if (requested && CANCEL_BY_HIT_ALLOWED && window <= cancel_window_of(requested)) {
            set_action(requested);
            return;
        }
        if (((input_bc > 0 && input_bc < 3) || previous_input.buttons[InputButtonBC] > 0) &&
            can_afford_hand_card(0) && grounded) {
            if (try_use_skill_or_system_card(window))
                return;
            short const card = hand[0].record_id;
            if (window <= 100 && card >= TomoriCardCarousel && card <= TomoriCardCurtain &&
                CANCEL_BY_HIT_ALLOWED) {
                start_spell_card(card - TomoriCardCarousel + TomoriSpellCarousel, window);
                return;
            }
        }
        // The two commands that end like a quarter circle come first. The CPU
        // has no input history and asks for them through requested_action.
        if (input_binding && CANCEL_BY_HIT_ALLOWED) {
            unsigned char button = match_command("424X", 4, 25);
            if ((button == 2 || button == 3) && spirit >= SkillCost) {
                short const action = (grounded ? TomoriNeedle : TomoriAirNeedle) + button - 2;
                if (SKILL_ALLOWED(action, skill_cancel_blocked_4))
                    START_SKILL(action, skill_cancel_blocked_4);
            }
            button = grounded ? match_command("246X", 4, 25) : 0;
            if (button == 2 || button == 3) {
                short const action = TomoriBlackout + button - 2;
                if (spirit >= (button == 3 ? 2 * SkillCost : SkillCost) && !in_darkness() &&
                    SKILL_ALLOWED(action, skill_cancel_blocked_4))
                    START_SKILL(action, skill_cancel_blocked_4);
            }
        }
        if (CANCEL_BY_HIT_ALLOWED) {
            unsigned char *const blocked[] = {&skill_cancel_blocked_0, &skill_cancel_blocked_1,
                                              &skill_cancel_blocked_2, &skill_cancel_blocked_3};
            for (int i = 0; i < 4; ++i) {
                SkillInput const &skill = SkillInputs[i];
                short const base = grounded ? skill.ground : skill.air;
                bool const heavy = (secondary_command_flags & skill.heavy) != 0;
                if (!base || !(heavy || (secondary_command_flags & skill.light)))
                    continue;
                if (spirit < SkillCost && skill.ground != TomoriSetLamp) // light costs nothing
                    continue;
                if (SKILL_ALLOWED(base + heavy, *blocked[skill.slot]))
                    START_SKILL(base + heavy, *blocked[skill.slot]);
            }
        }
    }

#define TRY_ACTION(key)                       \
    do {                                      \
        if (window <= cancel_window_of(key))  \
            START_ACTION(key);                \
    } while (0)

    if (weather != WEATHER_SPRING_HAZE && ((released_a > 0 && released_a < 3) || input_a == 2 ||
                                           previous_input.buttons[InputButtonA] > 0)) {
        if (grounded) {
            if (current_action == FighterGroundDashForward && input_vertical == 0 && FORWARD_HELD)
                TRY_ACTION(FighterDashAttackA);
            if (CANCEL_BY_HIT_ALLOWED) {
                if (DOWN_HELD && FORWARD_HELD)
                    TRY_ACTION(FighterAttack3A);
                if (DOWN_HELD && (window <= cancel_window_of(FighterAttack2A) ||
                                  current_action == FighterAttack2A))
                    START_ACTION(FighterAttack2A);
                if (input_vertical == 0 && FORWARD_HELD)
                    TRY_ACTION(FighterAttack6A);
            }
            if (attack_state.collision_result != CollisionNone &&
                attack_state.collision_result != CollisionReversalContact) {
                if (current_action == FighterAttackAAA)
                    START_ACTION(FighterAttackAAAA);
                if (current_action == FighterAttackAA)
                    START_ACTION(FighterAttackAAA);
                if (current_action == FighterAttackA)
                    START_ACTION(FighterAttackAA);
            }
            if (CANCEL_BY_HIT_ALLOWED) {
                if (std::fabs(position_x - attack_state.opponent->position_x) > 140.0f)
                    TRY_ACTION(FighterAttackFarA);
                TRY_ACTION(FighterAttackA);
            }
        } else if (CANCEL_BY_HIT_ALLOWED) {
            if ((input_vertical < 0 || previous_input.vertical < 0) && input_horizontal == 0)
                TRY_ACTION(FighterAirAttack8A);
            if (DOWN_HELD)
                TRY_ACTION(FighterAirAttack2A);
            if (input_vertical == 0 && FORWARD_HELD)
                TRY_ACTION(FighterAirAttack6A);
            TRY_ACTION(FighterAirAttackA);
        }
    }

    if (spirit < SkillCost)
        return;
    bool const dashing = current_action == FighterGroundDashForward &&
                         weather != WEATHER_SPRING_HAZE && input_vertical == 0 && FORWARD_HELD;
    if ((released_b > 0 && released_b < 3) || input_b == 2 ||
        previous_input.buttons[InputButtonB] > 0) {
        if (grounded && dashing)
            START_ACTION(FighterDashShotB);
        if (CANCEL_BY_HIT_ALLOWED) {
            if (DOWN_HELD)
                TRY_ACTION(grounded ? FighterShot2B : FighterAirShot2B);
            if (input_vertical == 0 && FORWARD_HELD)
                TRY_ACTION(grounded ? FighterShot6B : FighterAirShot6B);
            TRY_ACTION(grounded ? FighterShotB : FighterAirShotB);
        }
    }
    if ((released_c > 0 && released_c < 3) || input_c == 2 ||
        previous_input.buttons[InputButtonC] > 0) {
        if (grounded && dashing)
            START_ACTION(FighterDashShotC);
        if (CANCEL_BY_HIT_ALLOWED) {
            if (DOWN_HELD)
                TRY_ACTION(grounded ? FighterShot2C : FighterAirShot2C);
            if (input_vertical == 0 && FORWARD_HELD)
                TRY_ACTION(grounded ? FighterShot6C : FighterAirShot6C);
            TRY_ACTION(grounded ? FighterShotC : FighterAirShotC);
        }
    }
#undef TRY_ACTION
}

// --- Computer control ----------------------------------------------------------

// The policy most of the cast shares, and on top of it what is hers alone.
void Tomori::update_cpu_action_policy()
{
    static_cast<Komachi *>(static_cast<CharacterEx *>(this))->Komachi::update_cpu_action_policy();
    requested_action = 0;
    input_ab = 0;
    Character const *const other = attack_state.opponent;
    if (other->attack_state.health <= 0 || attack_state.health <= 0)
        return;

    bool const grounded = ON_SURFACE;
    bool const idle = current_action < FighterLastBeforeHitReaction ||
                      current_action == FighterGroundDashForward;
    bool const contact = current_action >= FighterAttackA && current_action < TomoriSpellCarousel &&
                         attack_state.collision_result == CollisionHitConfirm;
    if (!idle && !contact)
        return;
    float const gap = std::fabs(other->position_x - position_x);
    int const roll = selector_random_roll(1000);

    if (hand_count > 0 && grounded && hand[0].record_id >= TomoriCardCarousel &&
        hand[0].record_id <= TomoriCardCurtain && roll < (contact ? 90 : 7)) {
        input_bc = 2;
        return;
    }
    bool const spell_card = hand_count > 0 && hand[0].record_id >= TomoriCardCarousel;
    if (!spell_card && hand_count > 0 && idle && roll >= 980) {
        // Looks for a spell card; a skill card at the front is played now and then.
        if (grounded && gap > 250.0f && roll >= 996)
            input_bc = 2;
        else if (hand_count > 1)
            input_ab = 1;
        return;
    }
    if (!lamp_lit()) {
        if (roll < 60 && gap > 180.0f)
            requested_action = grounded ? TomoriSetLamp : TomoriAirSetLamp;
        return;
    }
    if (spirit < 400)
        return;
    bool const shadow_near = shadow_present && std::fabs(other->position_x - shadow_x) < 130.0f;
    if (contact) {
        if (roll < 40)
            requested_action = grounded ? TomoriFox + roll % 2 : TomoriAirBird + roll % 2;
        else if (roll < 60)
            requested_action = (grounded ? TomoriNeedle : TomoriAirNeedle) + roll % 2;
    } else if (roll < 7) {
        requested_action = (grounded ? TomoriNeedle : TomoriAirNeedle) + roll % 2;
    } else if (roll < 10 && grounded && !in_darkness()) {
        requested_action = TomoriBlackout + roll % 2;
    } else if (roll < 16 && grounded && gap > 260.0f) {
        requested_action = TomoriTossLamp; // over their head: now they stand between
    } else if (roll < 30 && shadow_near && gap > 200.0f) {
        requested_action = (grounded ? TomoriSwap : TomoriAirSwap) + roll % 2;
    } else if (roll < 42 && grounded && gap < 420.0f) {
        requested_action = other->position_y > 140.0f ? TomoriBird + roll % 2
                                                      : TomoriFox + roll % 2;
    }
}

// She has no spell cards of the story, so a script that hands her over fights normally.
void Tomori::update_control_mode()
{
    input_horizontal = 0;
    input_vertical = 0;
    if (current_action == FighterStoryIdle)
        set_action(FighterStand);
    update_cpu_action_policy();
}
