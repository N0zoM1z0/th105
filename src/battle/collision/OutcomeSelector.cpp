#include "Collision.hpp"

namespace th105 {

struct BattleInputGate;
extern BattleInputGate *g_battle_input_gate;
extern int g_battle_difficulty;

int __cdecl selector_random_roll(int limit);

int Character::select_outcome_path_from_frame_flags(unsigned frame_flags)
{
    if ((frame_flags & 0x10) != 0) {
        return 0;
    }
    if (guard_disabled_time != 0) {
        return 0;
    }

    const unsigned current_flags = attack_state.collision_frame->flags_4c;
    if ((current_flags & 0x200) != 0) {
        return 6;
    }
    if ((current_flags & 0x10) == 0) {
        return 0;
    }

    if (static_cast<unsigned char>(is_state_13c_in_96_c7(this)) != 0) {
        if (input_binding == 0) {
            if (fighter_category == 3) {
                if (reinterpret_cast<int *>(g_battle_input_gate)[8] == 2) {
                    input_vertical = 0;
                } else if (reinterpret_cast<int *>(g_battle_input_gate)[8] == 3) {
                    input_vertical = 1;
                } else if ((frame_flags & 2) == 0) {
                    input_vertical = 1;
                } else {
                    input_vertical = 0;
                }
            } else if ((frame_flags & 2) == 0) {
                input_vertical = 1;
            } else {
                input_vertical = 0;
            }
        }
    } else {
        if (input_binding == 0) {
            bool ready = false;
            if (fighter_category == 3) {
                input_vertical = 0;
                input_horizontal = 0;
                ready = reinterpret_cast<int *>(g_battle_input_gate)[3] > 0;
            } else {
                switch (g_battle_difficulty) {
                case 0:
                    if (static_cast<unsigned>(selector_random_roll(100)) < 70) {
                        ready = true;
                    }
                    break;
                case 1:
                    if (static_cast<unsigned>(selector_random_roll(100)) < 95) {
                        ready = true;
                    }
                    break;
                default:
                    ready = true;
                    break;
                }
            }

            if (ready) {
                if (attack_state.opponent->position_x - position_x > 0.0f) {
                    input_horizontal = -1;
                } else {
                    input_horizontal = 1;
                }
                if (fighter_category == 3) {
                    if (reinterpret_cast<int *>(g_battle_input_gate)[8] == 2) {
                        input_vertical = 0;
                    } else if (reinterpret_cast<int *>(g_battle_input_gate)[8] == 3) {
                        input_vertical = 1;
                    } else if ((frame_flags & 2) == 0) {
                        input_vertical = 1;
                    } else {
                        input_vertical = 0;
                    }
                } else if ((frame_flags & 2) == 0) {
                    input_vertical = 1;
                } else {
                    input_vertical = 0;
                }
            }
        }

        if (gate_4ed == 0 &&
            ((attack_state.opponent->position_x - position_x) * input_horizontal > 0.0f ||
             input_horizontal == 0)) {
            return 0;
        }
    }

    if (static_cast<unsigned char>(is_y_at_or_below_stage_surface(this)) == 0 ||
        (attack_state.collision_frame->flags_4c & 4) != 0) {
        return (frame_flags & 8) != 0 ? 5 : 0;
    }
    if (input_vertical > 0) {
        if ((frame_flags & 4) != 0) {
            return 3;
        }
        if ((frame_flags & 0x40) == 0) {
            return 4;
        }
        return 0;
    }
    if ((frame_flags & 2) != 0) {
        return 1;
    }
    if ((frame_flags & 0x40) == 0) {
        return 2;
    }
    return 0;
}

} // namespace th105
