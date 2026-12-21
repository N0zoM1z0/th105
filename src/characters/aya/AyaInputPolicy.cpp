#include "characters/aya/AyaInputPolicy.hpp"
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
#define B(offset) FIELD(unsigned char, offset)
#define F(offset) FIELD(float, offset)
#define SURFACE (static_cast<unsigned char>(is_y_at_or_below_stage_surface(this)) != 0)
#define PERMITTED ((current_action > 299 && static_cast<int>(attack_state.collision_result) != 0 && static_cast<int>(attack_state.collision_result) != 3) || current_action < 300)
#define OVERRIDE(flag) (current_action >= 500 && current_action <= 599 && B(flag) == 0)
#define COMMAND_OK(key, flag) (window <= lookup_command_gate_value(key) || OVERRIDE(flag))
#define INPUT_SNAPSHOT (reinterpret_cast<Character *>(this)->previous_input)
#define UP (input_vertical > 0 || INPUT_SNAPSHOT.vertical > 0)
#define FORWARD (input_horizontal * facing > 0 || INPUT_SNAPSHOT.horizontal * facing > 0)
#define DISPATCH(key, flag) { B(flag) = 1; reset_input_history(this); if (window >= 10) combo_modifiers |= 8; set_action(key); return; }
#define ACTION(key) { set_action(key); reinterpret_cast<Character *>(this)->reset_input_snapshot(); return; }
} // namespace th105

void Aya::dispatch_input()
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
            if (movement_override && window >= 10 && try_dispatch_signed_gate_actions_208_210()) return;
            if (try_ground_border_escape()) return;
            if (try_dispatch_threshold_gated_actions_208_210(window, movement_override)) return;
            if (try_dispatch_mirrored_gate_actions_200_201(window, movement_override)) return;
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
                    case 200: set_action_and_finalize_command(600, window); return;
                    case 201: set_action_and_finalize_command(601, window); return;
                    case 202: set_action_and_finalize_command(602, window); return;
                    case 205: set_action_and_finalize_command(605, window); return;
                    case 206: set_action_and_finalize_command(606, window); return;
                    case 211: set_action_and_finalize_command(611, window); return;
                    case 212: set_action_and_finalize_command(612, window); return;
                    }
                }
            }
            if (spirit >= 200 && PERMITTED) {
                if (secondary_command_flags & COMMAND_421_C) {
                    if (skill_levels[7] >= 1 && COMMAND_OK(565, 0x757)) DISPATCH(565, 0x757);
                    if (COMMAND_OK(561, 0x757)) DISPATCH(561, 0x757);
                }
                if (secondary_command_flags & COMMAND_421_B) {
                    if (skill_levels[7] >= 1 && COMMAND_OK(565, 0x757)) DISPATCH(565, 0x757);
                    if (COMMAND_OK(560, 0x757)) DISPATCH(560, 0x757);
                }
                if (secondary_command_flags & COMMAND_236_C) {
                    if (skill_levels[8] >= 1 && COMMAND_OK(511, 0x754)) DISPATCH(511, 0x754);
                    if (skill_levels[4] >= 1 && COMMAND_OK(506, 0x754)) DISPATCH(506, 0x754);
                    if (COMMAND_OK(500, 0x754)) DISPATCH(500, 0x754);
                }
                if (secondary_command_flags & COMMAND_236_B) {
                    if (skill_levels[8] >= 1 && COMMAND_OK(510, 0x754)) DISPATCH(510, 0x754);
                    if (skill_levels[4] >= 1 && COMMAND_OK(505, 0x754)) DISPATCH(505, 0x754);
                    if (COMMAND_OK(500, 0x754)) DISPATCH(500, 0x754);
                }
                if (secondary_command_flags & COMMAND_214_C) {
                    if (skill_levels[9] >= 1 && COMMAND_OK(530, 0x755)) DISPATCH(530, 0x755);
                    if (skill_levels[5] >= 1 && COMMAND_OK(526, 0x755)) DISPATCH(526, 0x755);
                    if (COMMAND_OK(521, 0x755)) DISPATCH(521, 0x755);
                }
                if (secondary_command_flags & COMMAND_214_B) {
                    if (skill_levels[9] >= 1 && COMMAND_OK(530, 0x755)) DISPATCH(530, 0x755);
                    if (skill_levels[5] >= 1 && COMMAND_OK(525, 0x755)) DISPATCH(525, 0x755);
                    if (COMMAND_OK(520, 0x755)) DISPATCH(520, 0x755);
                }
                if (secondary_command_flags & COMMAND_2N2_C) {
                    if (skill_levels[10] >= 1 && COMMAND_OK(551, 0x756)) DISPATCH(551, 0x756);
                }
                if (secondary_command_flags & COMMAND_2N2_B) {
                    if (skill_levels[10] >= 1 && COMMAND_OK(550, 0x756)) DISPATCH(550, 0x756);
                }
            }
        } else {
            if (((input_bc > 0 && input_bc < 3) || static_cast<unsigned>(INPUT_SNAPSHOT.buttons[5]) > 0) && can_afford_hand_entry(0)
                && window <= 100 && hand[0].record_id >= 200 && hand[0].record_id <= 299 && PERMITTED) {
                switch (hand[0].record_id) {
                case 203: set_action_and_finalize_command(603, window); return;
                case 211: set_action_and_finalize_command(661, window); return;
                case 212: set_action_and_finalize_command(662, window); return;
                }
            }
            if (spirit >= 200 && PERMITTED) {
                if (secondary_command_flags & COMMAND_421_C) {
                    if (skill_levels[7] >= 1 && COMMAND_OK(567, 0x757)) DISPATCH(567, 0x757);
                }
                if (secondary_command_flags & COMMAND_421_B) {
                    if (skill_levels[7] >= 1 && COMMAND_OK(567, 0x756)) DISPATCH(567, 0x757);
                }
                if (secondary_command_flags & COMMAND_236_C) {
                    if (skill_levels[4] >= 1 && COMMAND_OK(508, 0x754)) DISPATCH(508, 0x754);
                    if (COMMAND_OK(502, 0x754)) DISPATCH(502, 0x754);
                }
                if (secondary_command_flags & COMMAND_236_B) {
                    if (skill_levels[4] >= 1 && COMMAND_OK(507, 0x754)) DISPATCH(507, 0x754);
                    if (COMMAND_OK(502, 0x754)) DISPATCH(502, 0x754);
                }
                if (secondary_command_flags & COMMAND_214_C) {
                    if (skill_levels[9] >= 1 && COMMAND_OK(532, 0x755)) DISPATCH(532, 0x755);
                    if (skill_levels[5] >= 1 && COMMAND_OK(528, 0x755)) DISPATCH(528, 0x755);
                    if (skill_levels[5] == 0 && skill_levels[9] == 0 && COMMAND_OK(523, 0x755)) DISPATCH(523, 0x755);
                }
                if (secondary_command_flags & COMMAND_214_B) {
                    if (skill_levels[9] >= 1 && COMMAND_OK(532, 0x755)) DISPATCH(532, 0x755);
                    if (skill_levels[5] >= 1 && COMMAND_OK(527, 0x755)) DISPATCH(527, 0x755);
                    if (skill_levels[5] == 0 && skill_levels[9] == 0 && COMMAND_OK(522, 0x755)) DISPATCH(522, 0x755);
                }
                if (secondary_command_flags & COMMAND_2N2_C) {
                    if (skill_levels[10] >= 1 && COMMAND_OK(553, 0x756)) DISPATCH(553, 0x756);
                    if (skill_levels[6] >= 1 && COMMAND_OK(546, 0x756)) DISPATCH(546, 0x756);
                    if (position_y <= 480.0 && COMMAND_OK(540, 0x756)) DISPATCH(540, 0x756);
                }
                if (secondary_command_flags & COMMAND_2N2_B) {
                    if (skill_levels[10] >= 1 && COMMAND_OK(552, 0x756)) DISPATCH(552, 0x756);
                    if (skill_levels[6] >= 1 && COMMAND_OK(545, 0x756)) DISPATCH(545, 0x756);
                    if (position_y <= 480.0 && COMMAND_OK(540, 0x756)) DISPATCH(540, 0x756);
                }
            }
        }
    }

    if (weather != WEATHER_SPRING_HAZE && ((released_a > 0 && released_a < 3) || static_cast<int>(input_a) == 2 || static_cast<unsigned>(INPUT_SNAPSHOT.buttons[0]) > 0)) {
        if (SURFACE) {
            if (current_action == 200 && input_vertical == 0 && FORWARD && window <= lookup_command_gate_value(305)) ACTION(305);
            if (PERMITTED) {
                if (UP && FORWARD && window <= lookup_command_gate_value(304)) ACTION(304);
                if (UP && (window <= lookup_command_gate_value(303) || current_action == 303)) ACTION(303);
                if (input_vertical == 0 && FORWARD && window <= lookup_command_gate_value(302)) ACTION(302);
            }
            if (static_cast<int>(attack_state.collision_result) != 0 && static_cast<int>(attack_state.collision_result) != 3) {
                if (current_action == 321) ACTION(322);
                if (current_action == 320) ACTION(321);
                if (current_action == 300) ACTION(320);
            }
            float const delta = position_x - *reinterpret_cast<float *>(FIELD(unsigned char *, 0x170) + 0xEC);
            float const distance = static_cast<float>(std::fabs(delta));
            if (distance > 90.0f && window <= lookup_command_gate_value(301) && PERMITTED) ACTION(301);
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
        if (SURFACE) {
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
            if (current_action == 200 && weather != WEATHER_SPRING_HAZE && input_vertical == 0 && FORWARD && window <= lookup_command_gate_value(418)) ACTION(418);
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
            if (UP && FORWARD && spirit >= 200 && window <= lookup_command_gate_value(416)) ACTION(416);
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
#undef DISPATCH
#undef FORWARD
#undef UP
#undef COMMAND_OK
#undef OVERRIDE
#undef PERMITTED
#undef SURFACE
#undef F
#undef B
#undef C
#undef S
#undef U
#undef I
#undef FIELD
}
