#include "Collision.hpp"

namespace th105 {

struct BattleInputGate;
extern BattleInputGate *g_battle_input_gate;
extern int g_battle_difficulty;

int __cdecl selector_random_roll(int limit);

int Fighter::select_outcome_path_from_frame_flags(unsigned frame_flags)
{
    if ((frame_flags & 0x10) != 0) {
        return 0;
    }
    if (blocker_48e != 0) {
        return 0;
    }

    const unsigned current_flags = frame_158->flags_4c;
    if ((current_flags & 0x200) != 0) {
        return 6;
    }
    if ((current_flags & 0x10) == 0) {
        return 0;
    }

    if (static_cast<unsigned char>(is_state_13c_in_96_c7(this)) != 0) {
        if (field_6b0 == 0) {
            if (state_72c == 3) {
                if (reinterpret_cast<int *>(g_battle_input_gate)[8] == 2) {
                    field_6b8 = 0;
                } else if (reinterpret_cast<int *>(g_battle_input_gate)[8] == 3) {
                    field_6b8 = 1;
                } else if ((frame_flags & 2) == 0) {
                    field_6b8 = 1;
                } else {
                    field_6b8 = 0;
                }
            } else if ((frame_flags & 2) == 0) {
                field_6b8 = 1;
            } else {
                field_6b8 = 0;
            }
        }
    } else {
        if (field_6b0 == 0) {
            bool ready = false;
            if (state_72c == 3) {
                field_6b8 = 0;
                field_6b4 = 0;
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
                if (other_fighter_170->position_x - position_x > 0.0f) {
                    field_6b4 = -1;
                } else {
                    field_6b4 = 1;
                }
                if (state_72c == 3) {
                    if (reinterpret_cast<int *>(g_battle_input_gate)[8] == 2) {
                        field_6b8 = 0;
                    } else if (reinterpret_cast<int *>(g_battle_input_gate)[8] == 3) {
                        field_6b8 = 1;
                    } else if ((frame_flags & 2) == 0) {
                        field_6b8 = 1;
                    } else {
                        field_6b8 = 0;
                    }
                } else if ((frame_flags & 2) == 0) {
                    field_6b8 = 1;
                } else {
                    field_6b8 = 0;
                }
            }
        }

        if (gate_4ed == 0 &&
            ((other_fighter_170->position_x - position_x) * field_6b4 > 0.0f ||
             field_6b4 == 0)) {
            return 0;
        }
    }

    if (static_cast<unsigned char>(is_y_at_or_below_stage_surface(this)) == 0 ||
        (frame_158->flags_4c & 4) != 0) {
        return (frame_flags & 8) != 0 ? 5 : 0;
    }
    if (field_6b8 > 0) {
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
