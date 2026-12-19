#include "SakuyaControlMode.hpp"
#include "battle/spell/SpellRuntime.hpp"
#include <deque>
#include "characters/RosterFighters.hpp"

using namespace th105;
namespace th105 {
#define FIELD(t,o) (*reinterpret_cast<t *>(reinterpret_cast<unsigned char *>(this)+(o)))
#define I(o) FIELD(int,o)
#define S(o) FIELD(short,o)
#define C(o) FIELD(signed char,o)
#define F(o) FIELD(float,o)
#define PEER_VALUE (*reinterpret_cast<short *>(FIELD(unsigned char *,0x170)+0x174))
#define R(n) static_cast<unsigned>(selector_random_roll(n))
#define READY (current_action==700 || current_action==0)
#define FRONT ((*reinterpret_cast<std::deque<FighterSequenceSlot> *>(reinterpret_cast<unsigned char *>(this) + 0x55C))[0].record_id_00)
} // namespace th105

void Sakuya::update_control_mode()
{
    --control_delay;
    primary_command_flags=0; secondary_command_flags=0;
    input_horizontal=0; input_vertical=0; I(0x6BC)=0; I(0x6C0)=0;
    I(0x6C4)=0; I(0x6C8)=0; I(0x6CC)=0; I(0x6D0)=0;
    if (current_action>49 && current_action<150) {
        control_step=0; control_phase=0; control_word_1=0; control_delay=0; control_word_0=0;
    }
    if (current_action<=199) { control_step=0; control_word_0=0; }
    if (hand_count<1) return;
    switch (FRONT) {
    case 0: case 1: case 2: case 3:
        if (control_phase==0 && READY) { set_action(770); control_phase=1; return; }
        if (control_phase==1 && PEER_VALUE>0 && READY) {
            face_opponent_and_flip_horizontal_velocity();
            if (R(100)<=50) { set_action(710); control_phase=2; return; }
            set_action(711);
            policy_x=static_cast<float>(R(6))-3.0;
            policy_y=static_cast<float>(R(3))+12.0;
            control_phase=2; policy_scale=0.5f; return;
        }
        if (control_phase==2 && PEER_VALUE>0 && READY) {
            face_opponent_and_flip_horizontal_velocity();
            if (facing==1) {
                if (position_x<180.0f) {
                    set_action(705); motion_x=6.0f;
                    control_delay=static_cast<short>(selector_random_roll(60)+60); return;
                }
                if (R(100)>50) {
                    set_action(705); motion_x=6.0f;
                    control_delay=static_cast<short>(selector_random_roll(60)+90); return;
                } else {
                    set_action(706); motion_y=-6.0f;
                    control_delay=static_cast<short>(selector_random_roll(60)+90); return;
                }
            } else {
                if (position_x>1100.0f) {
                    set_action(705); motion_x=6.0f;
                    control_delay=static_cast<short>(selector_random_roll(60)+60); return;
                }
                if (R(100)>50) {
                    set_action(705); motion_x=6.0f;
                    control_delay=static_cast<short>(selector_random_roll(60)+90); return;
                } else {
                    set_action(706); motion_y=-6.0f;
                    control_delay=static_cast<short>(selector_random_roll(60)+90); return;
                }
            }
        }

        if (current_action==705 || current_action==706) {
            if (facing==1 && position_x>1220.0f && velocity_x>0.0f) facing=-1;
            if (facing==-1 && position_x<60.0 && velocity_x>0.0f) facing=1;
            if (control_delay<=0) { control_phase=1; set_action(700); return; }
        }
        return;
    case 4: case 5: case 6: case 7:
        if (control_phase==0 && READY) { set_action(770); control_phase=1; return; }
        if (control_phase==1 && READY) {
            set_action(720); control_phase=2; face_opponent_and_flip_horizontal_velocity(); return;
        }
        if (control_phase==2 && READY) {
            set_action(721);
            policy_x=static_cast<float>(R(6))-3.0;
            policy_y=static_cast<float>(R(3))+12.0;
            policy_scale=0.5f; control_phase=3;
            face_opponent_and_flip_horizontal_velocity(); return;
        }
        if (control_phase==3 && READY) {
            switch (g_battle_difficulty) {
            case 3: control_delay=10; control_phase=4; break;
            case 2: control_delay=15; control_phase=4; break;
            case 1: control_delay=20; control_phase=4; break;
            case 0: control_delay=30; control_phase=4; break;
            default: control_phase=4; break;
            }
        }
        if (control_phase==4 && control_delay<=0 && READY) {
            set_action(722); face_opponent_and_flip_horizontal_velocity(); control_phase=1;
        }
        return;
    case 8: case 9: case 10: case 11:
        if (control_phase==0 && READY) { set_action(770); control_phase=1; return; }
        if (control_phase==1 && READY) {
            set_action(730); control_phase=2; face_opponent_and_flip_horizontal_velocity(); return;
        }
        if (control_phase==2 && READY) {
            switch (g_battle_difficulty) {
            case 3: control_delay=10; break;
            case 2: control_delay=15; break;
            case 1: control_delay=20; break;
            case 0: control_delay=30; break;
            }
            control_phase=3;
        }
        if (control_phase==3 && control_delay<=0 && READY) {
            set_action(722); face_opponent_and_flip_horizontal_velocity(); control_phase=1;
        }
        return;
    case 248: case 249: case 250: case 251:
    case 252: case 253: case 254: case 255:
        if (current_action==700) set_action(0);
        update_cpu_action_policy(); return;
    case 12: case 13: case 14: case 15:
        if (control_phase==0 && READY) { set_action(770); control_phase=1; return; }
        if (control_phase==1 && READY) {
            set_action(740); control_phase=2; face_opponent_and_flip_horizontal_velocity(); return;
        }
        if (control_phase==2 && READY) {
            switch (g_battle_difficulty) {
            case 3: control_delay=10; break;
            case 2: control_delay=15; break;
            case 1: control_delay=20; break;
            case 0: control_delay=30; break;
            }
            control_phase=3;
        }
        if (control_phase==3 && control_delay<=0 && READY) {
            set_action(722); face_opponent_and_flip_horizontal_velocity(); control_phase=1;
        }
        return;
    }
}

namespace th105 {
#undef FRONT
#undef READY
#undef R
#undef PEER_VALUE
#undef F
#undef C
#undef S
#undef I
#undef FIELD
}
