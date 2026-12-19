#include "TenshiControlMode.hpp"
#include "battle/spell/SpellRuntime.hpp"
#include <deque>
#include "characters/RosterFighters.hpp"

using namespace th105;
namespace th105 {
#define FIELD(t,o) (*reinterpret_cast<t *>(reinterpret_cast<unsigned char *>(this)+(o)))
#define I(o) FIELD(int,o)
#define S(o) FIELD(short,o)
#define C(o) FIELD(signed char,o)
#define B(o) FIELD(unsigned char,o)
#define F(o) FIELD(float,o)
#define PEER_VALUE (*reinterpret_cast<short *>(FIELD(unsigned char *,0x170)+0x174))
#define R(n) static_cast<unsigned>(selector_random_roll(n))
#define READY (current_action==700 || current_action==0)
#define FRONT ((*reinterpret_cast<std::deque<FighterSequenceSlot> *>(reinterpret_cast<unsigned char *>(this) + 0x55C))[0].record_id_00)
} // namespace th105

void Tenshi::update_control_mode()
{
    --control_delay;
    primary_command_flags=0; secondary_command_flags=0;
    input_horizontal=0; input_vertical=0; input_a=0; input_b=0;
    input_c=0; input_d=0; input_ab=0; input_bc=0;
    if (current_action>49 && current_action<150) {
        control_step=0; control_phase=0; control_word_1=0; control_delay=0; control_word_0=0;
    }
    if (current_action<=199) { control_step=0; control_word_0=0; }
    if (PEER_VALUE<=0) return;
    if (current_action>=50 && current_action<=199) { control_phase=0; control_step=0; }
    if (hand_count<1) return;
    switch (FRONT) {
    case 0: case 1: case 2: case 3:
        if (control_phase==0 && current_action==700) {
            set_action(770); control_phase=1; return;
        }
        if (PEER_VALUE<=0) return;
        if (control_phase==1 && READY) {
            face_opponent_and_flip_horizontal_velocity();
            control_phase=2; set_action(710); return;
        }
        if (control_phase==2 && READY) {
            face_opponent_and_flip_horizontal_velocity();
            if (position_x<=640.0f) {
                policy_x=static_cast<float>(R(12))*static_cast<float>(facing);
                policy_y=static_cast<float>(R(4))+12.0;
            } else {
                policy_x=-static_cast<float>(R(12))*static_cast<float>(facing);
                policy_y=static_cast<float>(R(4))+12.0;
            }
            policy_scale=0.35f; set_action(701); control_phase=1; return;
        }
        return;
    case 4: case 5: case 6: case 7:
        if (control_phase==0 && current_action==700) {
            set_action(770); control_phase=1; return;
        }
        if (PEER_VALUE<=0) return;
        if (control_phase==1 && (current_action==0 || current_action==700)) set_action(720);
        return;
    case 8: case 9: case 10: case 11: {
        if (control_phase==0 && current_action==700) {
            set_action(770); control_phase=1; return;
        }
        if (PEER_VALUE<=0) return;
        if (control_phase!=1) return;
        // The native switch leaves the period uninitialized outside 0..3.
        int period;
        switch (g_battle_difficulty) {
        case 3: period=50; break;
        case 2: period=60; break;
        case 1: period=80; break;
        case 0: period=120; break;
        }
        float params[3];
        if (field_83c%period==0) {
            params[0]=static_cast<float>(R(40))+70.0;
            params[1]=6.0f; params[2]=9.0f;
            spawn_owned_object_via_manager(920,
                static_cast<float>(static_cast<float>(R(1000))+120.0),900.0f,
                static_cast<unsigned char>(facing),1,reinterpret_cast<const unsigned *>(params),3);
        }
        if (current_action==0 || current_action==700) { set_action(731); return; }
        ++field_83c; return;
    }
    case 12: case 13: case 14: case 15:
        if (control_phase==0 && current_action==700) {
            set_action(770); control_phase=1; return;
        }
        if (PEER_VALUE<=0) return;
        if (control_phase==1 && READY) { control_phase=2; set_action(740); return; }
        if (control_phase==2 && READY) {
            face_opponent_and_flip_horizontal_velocity();
            policy_x=static_cast<float>(R(8))+5.0;
            policy_y=static_cast<float>(R(4))+12.0;
            policy_scale=0.5f; set_action(701); control_phase=1; return;
        }
        return;
    case 248: case 249: case 250: case 251:
    case 252: case 253: case 254: case 255:
        if (current_action==700) set_action(0);
        update_cpu_action_policy(); return;
    case 16: case 17: case 18: case 19: {
        if (READY) { set_action(771); return; }
        float params[3];
        if (current_action==750 && sequence_index==1) {
            if (work_short_3==1 && attack_state.health<=7500) {
                work_float_4=2.0f;
                params[0]=0.0f; params[1]=0.0f; params[2]=18.0f;
                control_phase=1; work_short_3=2;
                melee_invulnerable_time=180; bullet_invulnerable_time=180; control_delay=180;
                spawn_owned_object_via_manager(940,
                    position_x+static_cast<float>(facing*30),
                    static_cast<float>(position_y+120.0),static_cast<unsigned char>(facing),1,reinterpret_cast<const unsigned *>(params),3);
            }
            if (work_short_3==2 && attack_state.health<=5000) {
                work_float_4=2.0f;
                params[0]=0.0f; params[1]=0.0f; params[2]=18.0f;
                control_phase=1; work_short_3=3;
                melee_invulnerable_time=180; bullet_invulnerable_time=180; control_delay=180;
                spawn_owned_object_via_manager(940,
                    position_x+static_cast<float>(facing*30),
                    static_cast<float>(position_y+120.0),static_cast<unsigned char>(facing),1,reinterpret_cast<const unsigned *>(params),3);
            }
            if (work_short_3==3 && attack_state.health<=2500) {
                work_float_4=2.0f;
                params[0]=0.0f; params[1]=0.0f; params[2]=18.0f;
                control_phase=1; work_short_3=4;
                melee_invulnerable_time=180; bullet_invulnerable_time=180; control_delay=180;
                spawn_owned_object_via_manager(940,
                    position_x+static_cast<float>(facing*30),
                    static_cast<float>(position_y+120.0),static_cast<unsigned char>(facing),1,reinterpret_cast<const unsigned *>(params),3);
            }
        }
        if (control_phase==0) { work_short_4=0; control_delay=240; }
        if (control_phase==1) {
            work_short_4=1;
            if (attack_state.health>=7500) {
                if (control_delay<=0) { control_delay=120; control_phase=2; work_short_1=0; work_short_4=2; }
            } else if (attack_state.health>=5000) {
                if (control_delay<=0) {
                    if (control_step==0) {
                        control_phase=2; work_short_4=2; control_delay=120; control_step=1; work_short_1=0; return;
                    }
                    if (control_step==1) {
                        control_phase=3; control_step=0; work_short_4=3; work_short_1=0; control_delay=60; return;
                    }
                }
            } else if (attack_state.health>=2500) {
                if (control_delay<=0) {
                    if (control_count==0) {
                        control_delay=180; control_phase=4; control_count=1; control_step=1; work_short_1=0; return;
                    }
                    if (control_step%3==0) {
                        control_delay=180; control_phase=4; ++control_step; work_short_1=0; return;
                    }
                    if (R(100)<50) {
                        ++control_step; control_delay=240; work_short_1=0; control_phase=2; work_short_4=2; return;
                    } else {
                        ++control_step; control_delay=240; work_short_1=0; control_phase=3; work_short_4=3; return;
                    }
                }
            } else if (control_delay<=0) {
                work_short_1=0; control_delay=60;
                if (g_battle_difficulty==0) control_delay=120;
                control_phase=7; work_short_4=4; return;
            }
        }
        if (control_phase==2) {
            work_short_4=2;
            if (control_delay<=0) { work_short_1=0; work_short_4=0; control_phase=6; control_delay=60; return; }
        }
        if (control_phase==3) {
            work_short_4=3;
            if (control_delay<=0) { work_short_1=0; work_short_4=0; control_phase=6; control_delay=60; return; }
        }
        if (control_phase==4) {
            work_short_4=4;
            if (control_delay<=0) { work_short_1=0; work_short_4=5; control_phase=5; control_delay=180; return; }
        }
        if (control_phase==5) {
            work_short_4=5;
            if (control_delay<=0) { work_short_1=0; work_short_4=0; control_phase=6; control_delay=60; return; }
        }
        if (control_phase==6) {
            work_short_4=0;
            if (control_delay<=0) { work_short_1=0; work_short_4=1; control_phase=1; control_delay=120; return; }
        }
        if (control_phase==7) {
            work_short_4=4;
            if (control_delay<=0) { work_short_1=0; work_short_4=6; control_phase=8; control_delay=60; return; }
        }
        if (control_phase==8) {
            work_short_4=5;
            if (control_delay<=0) { work_short_1=0; work_short_4=0; control_phase=1; control_delay=30; return; }
        }
        return;
    }
    }
}

namespace th105 {
#undef FRONT
#undef READY
#undef R
#undef PEER_VALUE
#undef F
#undef B
#undef C
#undef S
#undef I
#undef FIELD
}
