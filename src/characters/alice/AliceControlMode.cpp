#include "AliceControlMode.hpp"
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

void Alice::update_control_mode()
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
        if (control_phase==1) {
            if (PEER_VALUE>0) {
                if (READY) { face_opponent_and_flip_horizontal_velocity(); set_action(710); control_phase=2; return; }
            } else control_phase=2;
        }
        if (control_phase==2 && PEER_VALUE>0 && READY) {
            face_opponent_and_flip_horizontal_velocity();
            policy_x=10.0-static_cast<float>(R(20));
            policy_y=static_cast<float>(R(4))+10.0;
            policy_scale=0.5f; set_action(701); control_phase=3; return;
        }
        if (control_phase==3) {
            if (PEER_VALUE>0) {
                if (READY) { face_opponent_and_flip_horizontal_velocity(); set_action(711); control_phase=4; return; }
            } else control_phase=2;
        }
        if (control_phase==4 && PEER_VALUE>0 && READY) {
            face_opponent_and_flip_horizontal_velocity();
            policy_x=10.0-static_cast<float>(R(20));
            policy_y=static_cast<float>(R(4))+10.0;
            policy_scale=0.5f; set_action(701); control_phase=1; return;
        }
        return;
    case 4: case 5: case 6: case 7:
        if (control_phase==0 && READY) { set_action(770); control_phase=1; return; }
        if (control_phase==1) {
            if (PEER_VALUE>0) {
                if (READY) { face_opponent_and_flip_horizontal_velocity(); set_action(720); control_phase=2; return; }
            } else control_phase=1;
        }
        if (control_phase==2) {
            if (PEER_VALUE>0) {
                if (READY) { face_opponent_and_flip_horizontal_velocity(); set_action(721); control_phase=3; return; }
            } else control_phase=1;
        }
        if (control_phase==3 && PEER_VALUE>0 && READY) {
            face_opponent_and_flip_horizontal_velocity();
            policy_x=10.0-static_cast<float>(R(20));
            policy_y=static_cast<float>(R(4))+10.0;
            policy_scale=0.5f; set_action(701); control_phase=1; return;
        }
        return;
    case 8: case 9: case 10: case 11:
        if (control_phase==0 && READY) { set_action(770); control_phase=1; return; }
        if (control_phase==1 && READY) {
            face_opponent_and_flip_horizontal_velocity(); control_phase=2; set_action(730); return;
        }
        if (control_phase==2 && READY) {
            control_step=static_cast<short>(selector_random_roll(3));
            if (control_step==0) {
                policy_x=-static_cast<float>(R(8))-10.0;
                policy_y=static_cast<float>(R(4))+8.0;
                policy_scale=0.5f; set_action(703); control_phase=3; return;
            }
            if (control_step==1) {
                policy_y=static_cast<float>(R(4))+8.0;
                policy_scale=0.5f;
                policy_x=static_cast<float>(R(8))+10.0;
                set_action(702); control_phase=3; return;
            }
            if (control_step==2) {
                if (position_x<=640.0f) {
                    facing=1;
                    policy_x=static_cast<float>(R(12))+8.0;
                    policy_y=static_cast<float>(R(4))+8.0;
                } else {
                    facing=-1;
                    policy_x=static_cast<float>(R(12))+8.0;
                    policy_y=static_cast<float>(R(4))+8.0;
                }
                policy_scale=0.5f; set_action(702); control_phase=3; return;
            }
        }
        if (control_phase==3 && READY) {
            face_opponent_and_flip_horizontal_velocity(); control_phase=4; set_action(730); return;
        }
        if (control_phase==4 && READY) {
            control_step=static_cast<short>(selector_random_roll(3));
            if (control_step==0) {
                policy_x=-static_cast<float>(R(8))-10.0;
                policy_y=static_cast<float>(R(4))+8.0;
                policy_scale=0.5f; set_action(703); control_phase=1; return;
            }
            if (control_step==1) {
                policy_y=static_cast<float>(R(4))+8.0;
                policy_scale=0.5f;
                policy_x=static_cast<float>(R(8))+10.0;
                set_action(702); control_phase=1; return;
            }
            if (control_step==2) {
                if (position_x<=640.0f) {
                    facing=1;
                    policy_x=static_cast<float>(R(12))+8.0;
                    policy_y=static_cast<float>(R(4))+8.0;
                } else {
                    facing=-1;
                    policy_x=static_cast<float>(R(12))+8.0;
                    policy_y=static_cast<float>(R(4))+8.0;
                }
                policy_scale=0.5f; set_action(702); control_phase=1; return;
            }
        }
        return;
    case 12: case 13: case 14: case 15:
        if (control_phase==0 && READY) { set_action(770); control_phase=1; return; }
        if (control_phase==1 && READY) { control_phase=2; set_action(740); return; }
        return;
    case 248: case 249: case 250: case 251:
    case 252: case 253: case 254: case 255:
        if (current_action==700) set_action(0);
        update_cpu_action_policy(); return;
    case 16: case 17: case 18: case 19:
        if (current_action!=750) secondary_command_flags=750;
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
