#include "characters/alice/AliceInputPolicy.hpp"
#include "battle/collision/CollisionResults.hpp"
#include "battle/WeatherIds.hpp"
#include "characters/FighterCommandBits.hpp"
#include "battle/collision/Collision.hpp"
#include <cmath>
#include "characters/RosterFighters.hpp"

using namespace th105;
namespace th105 {
#define FIELD(type, offset) (*reinterpret_cast<type *>(reinterpret_cast<unsigned char *>(this) + offset))
#define I(offset) FIELD(int, offset)
#define U(offset) FIELD(unsigned, offset)
#define S(offset) FIELD(short, offset)
#define C(offset) FIELD(signed char, offset)
#define F(offset) FIELD(float, offset)
#define SURFACE (static_cast<unsigned char>(is_y_at_or_below_stage_surface(this)) != 0)
#define PERMITTED                                                                            \
    ((current_action > 299 && static_cast<int>(attack_state.collision_result) != 0 &&        \
      static_cast<int>(attack_state.collision_result) != th105::CollisionReversalContact) || \
     current_action < 300)
#define SKILL_CANCEL_AVAILABLE(cancel_blocked) (current_action >= 500 && current_action <= 599 && (cancel_blocked) == 0)
#define SKILL_ALLOWED(key, cancel_blocked) (window <= lookup_command_gate_value(key) || SKILL_CANCEL_AVAILABLE(cancel_blocked))
#define INPUT_SNAPSHOT (reinterpret_cast<Character *>(this)->previous_input)
#define UP (input_vertical > 0 || INPUT_SNAPSHOT.vertical > 0)
#define FORWARD (input_horizontal * facing > 0 || INPUT_SNAPSHOT.horizontal * facing > 0)
#define START_SKILL(key, cancel_blocked)          \
    {                                             \
        (cancel_blocked) = 1;                     \
        reset_input_history(this);                \
        if (window >= ComboCancelWindowThreshold) \
            combo_modifiers |= ComboSkillCancel;  \
        set_action(key);                          \
        return;                                   \
    }
#define ACTION(key) { set_action(key); reinterpret_cast<Character *>(this)->reset_input_snapshot(); return; }
} // namespace th105

void Alice::dispatch_input()
{
    short const window = attack_state.sequence_block->input_window_or_clash_rank;
    unsigned const flags = attack_state.collision_frame->state_flags;
    unsigned const allow_attack_input = flags & PatAllowFighterAttackInput;
    unsigned const movement_override = flags & PatFighterMovementInputOverride;
    if (static_cast<int>(input_ab) == 1 && current_action <= 599) {
        input_ab = 4;
        rotate_front_spell_sequence_entry_to_back();
        return;
    }
    if (allow_attack_input || movement_override) {
        if (secondary_command_flags >= FIGHTER_ACTION_REQUEST_FIRST && secondary_command_flags < FIGHTER_ACTION_REQUEST_END) {
            set_action(static_cast<unsigned short>(secondary_command_flags));
            reset_input_history(this);
            return;
        }
    }
    if (allow_attack_input || movement_override) {
        if (SURFACE) {
            if (movement_override && window >= 10 && try_high_jump_from_direction()) return;
            if (try_ground_border_escape()) return;
            if (try_high_jump_cancel(window, movement_override)) return;
            if (try_ground_dash(window, movement_override)) return;
        } else {
            if (try_air_border_escape()) return;
            int const air_movement_limit = (weather == WEATHER_WIND_AND_RAIN) + StandardAirMovementLimit;
            if (try_air_dash_forward(window, movement_override, air_movement_limit, 2)) return;
            if (try_air_dash_back(window, movement_override, air_movement_limit, 2)) return;
            if (try_start_flight(window, movement_override, air_movement_limit)) return;
        }
    }
    if (!allow_attack_input) return;
    if (skill_and_card_lock_frames == 0) {
        if (SURFACE) {
            if (((input_bc > 0 && input_bc < 3) || static_cast<unsigned>(INPUT_SNAPSHOT.buttons[5]) > 0) && can_afford_hand_entry(0)) {
                if (try_use_skill_or_system_card(window)) return;
                if (window <= 100 && hand[0].record_id >= 200 && hand[0].record_id <= 299 && PERMITTED) {
                    switch (hand[0].record_id) {
                    case 200: dispatch_spell_card_action(600, window); return;
                    case 201: dispatch_spell_card_action(601, window); return;
                    case 202: dispatch_spell_card_action(602, window); return;
                    case 203: dispatch_spell_card_action(603, window); return;
                    case 204: dispatch_spell_card_action(604, window); return;
                    case 205: dispatch_spell_card_action(605, window); return;
                    case 206: dispatch_spell_card_action(606, window); return;
                    case 207: dispatch_spell_card_action(607, window); return;
                    case 208: dispatch_spell_card_action(608, window); return;
                    case 209: dispatch_spell_card_action(SPELL_COMMAND_PLACED_DOLLS, window); return;
                    }
                }
            }
            if (spirit >= 200 && PERMITTED) {
                if (secondary_command_flags & COMMAND_623_C) {
                    if (skill_levels[9] >= 1 && SKILL_ALLOWED(531, skill_cancel_blocked_1)) START_SKILL(531, skill_cancel_blocked_1);
                    if (skill_levels[5] >= 1 && SKILL_ALLOWED(526, skill_cancel_blocked_1)) START_SKILL(526, skill_cancel_blocked_1);
                    if (SKILL_ALLOWED(521, skill_cancel_blocked_1)) START_SKILL(521, skill_cancel_blocked_1);
                }
                if (secondary_command_flags & COMMAND_623_B) {
                    if (skill_levels[9] >= 1 && SKILL_ALLOWED(530, skill_cancel_blocked_1)) START_SKILL(530, skill_cancel_blocked_1);
                    if (skill_levels[5] >= 1 && SKILL_ALLOWED(525, skill_cancel_blocked_1)) START_SKILL(525, skill_cancel_blocked_1);
                    if (SKILL_ALLOWED(520, skill_cancel_blocked_1)) START_SKILL(520, skill_cancel_blocked_1);
                }
                if (secondary_command_flags & COMMAND_236_C) {
                    if (skill_levels[4] >= 1 && SKILL_ALLOWED(506, skill_cancel_blocked_0)) START_SKILL(506, skill_cancel_blocked_0);
                    if (SKILL_ALLOWED(501, skill_cancel_blocked_0)) START_SKILL(501, skill_cancel_blocked_0);
                }
                if (secondary_command_flags & COMMAND_236_B) {
                    if (skill_levels[4] >= 1 && SKILL_ALLOWED(505, skill_cancel_blocked_0)) START_SKILL(505, skill_cancel_blocked_0);
                    if (SKILL_ALLOWED(500, skill_cancel_blocked_0)) START_SKILL(500, skill_cancel_blocked_0);
                }
                if (secondary_command_flags & COMMAND_214_C) {
                    if (skill_levels[6] >= 1 && SKILL_ALLOWED(546, skill_cancel_blocked_2)) START_SKILL(546, skill_cancel_blocked_2);
                    if (SKILL_ALLOWED(541, skill_cancel_blocked_2)) START_SKILL(541, skill_cancel_blocked_2);
                }
                if (secondary_command_flags & COMMAND_214_B) {
                    if (skill_levels[6] >= 1 && SKILL_ALLOWED(545, skill_cancel_blocked_2)) START_SKILL(545, skill_cancel_blocked_2);
                    if (SKILL_ALLOWED(540, skill_cancel_blocked_2)) START_SKILL(540, skill_cancel_blocked_2);
                }
                if (secondary_command_flags & COMMAND_2N2_B) {
                    if (doll_counters[PLACED_DOLL_COUNT] >= 1 && skill_levels[11] >= 1 &&
                        SKILL_ALLOWED(FIRE_DOLL_CHAIN, skill_cancel_blocked_3))
                        START_SKILL(FIRE_DOLL_CHAIN, skill_cancel_blocked_3);
                    if (skill_levels[7] >= 1 &&
                        SKILL_ALLOWED(COMMAND_ALL_ORBIT_DOLLS, skill_cancel_blocked_3) &&
                        doll_counters[ORBIT_DOLL_COUNT] >= 3)
                        START_SKILL(COMMAND_ALL_ORBIT_DOLLS, skill_cancel_blocked_3);
                    if (skill_levels[7] >= 1 &&
                        SKILL_ALLOWED(SUMMON_ORBIT_DOLL, skill_cancel_blocked_3) &&
                        doll_counters[ORBIT_DOLL_COUNT] <= 2)
                        START_SKILL(SUMMON_ORBIT_DOLL, skill_cancel_blocked_3);
                    if (doll_counters[PLACED_DOLL_COUNT] >= 1 &&
                        SKILL_ALLOWED(COMMAND_PLACED_DOLLS, skill_cancel_blocked_3))
                        START_SKILL(COMMAND_PLACED_DOLLS, skill_cancel_blocked_3);
                }
                if (secondary_command_flags & COMMAND_2N2_C) {
                    reset_input_history(this);
                    if (window >= 10) combo_modifiers |= 8;
                    if (doll_counters[PLACED_DOLL_COUNT] >= 1 && skill_levels[11] >= 1 &&
                        SKILL_ALLOWED(FIRE_DOLL_CHAIN, skill_cancel_blocked_3))
                        START_SKILL(FIRE_DOLL_CHAIN, skill_cancel_blocked_3);
                    if (skill_levels[7] >= 1 &&
                        SKILL_ALLOWED(COMMAND_ONE_ORBIT_DOLL, skill_cancel_blocked_3) &&
                        doll_counters[ORBIT_DOLL_COUNT] >= 1)
                        START_SKILL(COMMAND_ONE_ORBIT_DOLL, skill_cancel_blocked_3);
                    if (skill_levels[7] >= 1 &&
                        SKILL_ALLOWED(SUMMON_ORBIT_DOLL, skill_cancel_blocked_3) &&
                        doll_counters[ORBIT_DOLL_COUNT] == 0)
                        START_SKILL(SUMMON_ORBIT_DOLL, skill_cancel_blocked_3);
                    if (doll_counters[PLACED_DOLL_COUNT] >= 1 &&
                        SKILL_ALLOWED(COMMAND_PLACED_DOLLS, skill_cancel_blocked_3))
                        START_SKILL(COMMAND_PLACED_DOLLS, skill_cancel_blocked_3);
                }
            }
        } else {
            if ((input_bc > 0 && input_bc < 3) || static_cast<unsigned>(INPUT_SNAPSHOT.buttons[5]) > 0) can_afford_hand_entry(0);
            if (spirit >= 200 && PERMITTED) {
                if ((secondary_command_flags & COMMAND_623_C) && skill_levels[1] >= 2 &&
                    skill_levels[5] == 0 && skill_levels[9] == 0 &&
                    SKILL_ALLOWED(523, skill_cancel_blocked_1))
                    START_SKILL(523, skill_cancel_blocked_1);
                if ((secondary_command_flags & COMMAND_623_B) && skill_levels[1] >= 2 &&
                    skill_levels[5] == 0 && skill_levels[9] == 0 &&
                    SKILL_ALLOWED(522, skill_cancel_blocked_1))
                    START_SKILL(522, skill_cancel_blocked_1);
                if (secondary_command_flags & COMMAND_214_C) {
                    if (skill_levels[6] >= 1 && SKILL_ALLOWED(548, skill_cancel_blocked_2)) START_SKILL(548, skill_cancel_blocked_2);
                    if (skill_levels[6] == 0 && skill_levels[10] == 0 &&
                        SKILL_ALLOWED(546, skill_cancel_blocked_2))
                        START_SKILL(543, skill_cancel_blocked_2);
                }
                if (secondary_command_flags & COMMAND_214_B) {
                    if (skill_levels[6] >= 1 && SKILL_ALLOWED(547, skill_cancel_blocked_2)) START_SKILL(547, skill_cancel_blocked_2);
                    if (skill_levels[6] == 0 && skill_levels[10] == 0 &&
                        SKILL_ALLOWED(545, skill_cancel_blocked_2))
                        START_SKILL(542, skill_cancel_blocked_2);
                }
                if ((secondary_command_flags & COMMAND_236_C) && skill_levels[4] >= 1 &&
                    SKILL_ALLOWED(508, skill_cancel_blocked_0))
                    START_SKILL(508, skill_cancel_blocked_0);
                if ((secondary_command_flags & COMMAND_236_B) && skill_levels[4] >= 1 &&
                    SKILL_ALLOWED(507, skill_cancel_blocked_0))
                    START_SKILL(507, skill_cancel_blocked_0);
            }
        }
    }

    if (weather != WEATHER_SPRING_HAZE &&
        ((released_a > 0 && released_a < 3) || static_cast<int>(input_a) == 2 ||
         static_cast<unsigned>(INPUT_SNAPSHOT.buttons[0]) > 0)) {
        if (SURFACE) {
            if (current_action == 200 && input_vertical == 0 && FORWARD && window <= lookup_command_gate_value(305)) ACTION(305);
            if (PERMITTED) {
                if (UP && FORWARD && window <= lookup_command_gate_value(304)) ACTION(304);
                if (UP && window <= lookup_command_gate_value(303)) ACTION(303);
                if (input_vertical == 0 && FORWARD && window <= lookup_command_gate_value(302)) ACTION(302);
            }
            if (static_cast<int>(attack_state.collision_result) != 0 &&
                static_cast<int>(attack_state.collision_result) !=
                    th105::CollisionReversalContact) {
                if (current_action == 321) ACTION(322);
                if (current_action == 320) ACTION(321);
                if (current_action == 300) ACTION(320);
            }
            float const delta = position_x - *reinterpret_cast<float *>(FIELD(unsigned char *, 0x170) + 0xEC);
            float const distance = static_cast<float>(std::fabs(delta));
            if (distance > 140.0f && window <= lookup_command_gate_value(301) && PERMITTED) ACTION(301);
            if (window <= lookup_command_gate_value(300) && PERMITTED) ACTION(300);
        } else {
            if (PERMITTED) {
                if ((input_vertical < 0 || INPUT_SNAPSHOT.vertical < 0) && input_horizontal == 0
                    && window <= lookup_command_gate_value(309)) ACTION(309);
                if (UP && window <= lookup_command_gate_value(308)) ACTION(308);
                if (input_vertical == 0 && FORWARD && window <= lookup_command_gate_value(307)) ACTION(307);
                if (window <= lookup_command_gate_value(306) && PERMITTED) ACTION(306);
            }
        }
    }
    if ((released_b > 0 && released_b < 3) || static_cast<int>(input_b) == 2 || static_cast<unsigned>(INPUT_SNAPSHOT.buttons[1]) > 0) {
        if (static_cast<unsigned char>(is_y_at_or_below_stage_surface(this)) == 1) {
            if (current_action == 200 && weather != WEATHER_SPRING_HAZE && input_vertical == 0 && FORWARD) ACTION(408);
            if (PERMITTED) {
                if (UP && FORWARD && spirit >= 200 && window <= lookup_command_gate_value(402)) ACTION(402);
                if (UP && spirit >= 200 && window <= lookup_command_gate_value(402)) ACTION(402);
                if (input_vertical == 0 && FORWARD) {
                    if (spirit < 200) goto group6fc;
                    if (window <= lookup_command_gate_value(401)) ACTION(401);
                }
                if (spirit >= 200 && window <= lookup_command_gate_value(400) && PERMITTED) ACTION(400);
            }
        } else {
            if (PERMITTED) {
                if (UP) {
                    if (spirit < 200) goto group6fc;
                    if (window <= lookup_command_gate_value(406)) ACTION(406);
                }
                if (spirit >= 200 && window <= lookup_command_gate_value(404) && PERMITTED) ACTION(404);
            }
        }
    }
    group6fc:
    if ((released_c > 0 && released_c < 3) || static_cast<int>(input_c) == 2 || static_cast<unsigned>(INPUT_SNAPSHOT.buttons[2]) > 0) {
        if (SURFACE) {
            if (current_action == 200 && weather != WEATHER_SPRING_HAZE && input_vertical == 0 && FORWARD) ACTION(418);
            if (!PERMITTED) return;
            if (UP && FORWARD && spirit >= 200 && window <= lookup_command_gate_value(412)) ACTION(412);
            if (UP && spirit >= 200 && window <= lookup_command_gate_value(412)) ACTION(412);
            if (input_vertical == 0 && FORWARD) {
                if (spirit < 200) return;
                if (window <= lookup_command_gate_value(411)) ACTION(411);
            }
            if (spirit >= 200 && window <= lookup_command_gate_value(410) && PERMITTED) ACTION(410);
        } else {
            if (!PERMITTED) return;
            if (UP && spirit >= 200 && window <= lookup_command_gate_value(416)) ACTION(416);
            if (input_vertical == 0 && FORWARD) {
                if (spirit < 200) return;
                if (window <= lookup_command_gate_value(415)) ACTION(415);
            }
            if (spirit >= 200 && window <= lookup_command_gate_value(414) && PERMITTED) ACTION(414);
        }
    }
}

namespace th105 {
#undef ACTION
#undef START_SKILL
#undef FORWARD
#undef UP
#undef SKILL_ALLOWED
#undef SKILL_CANCEL_AVAILABLE
#undef PERMITTED
#undef SURFACE
#undef F
#undef C
#undef S
#undef U
#undef I
#undef FIELD
}
