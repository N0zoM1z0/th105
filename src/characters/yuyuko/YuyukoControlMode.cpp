#include "YuyukoControlMode.hpp"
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

void Yuyuko::update_control_mode()
{
    --control_delay;
    primary_command_flags=0; secondary_command_flags=0;
    input_horizontal=0; input_vertical=0; input_a=0; input_b=0;
    input_c=0; input_d=0; input_ab=0; input_bc=0;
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
            if (position_x<320.0f) {
                if (facing==1) {
                    policy_x=static_cast<float>(R(5))+5.0;
                    policy_y=static_cast<float>(R(4))+12.0;
                } else {
                    policy_x=-5.0-static_cast<float>(R(5));
                    policy_y=static_cast<float>(R(4))+12.0;
                }
            } else if (position_x>960.0) {
                if (facing==1) {
                    policy_x=-5.0-static_cast<float>(R(5));
                    policy_y=static_cast<float>(R(4))+12.0;
                } else {
                    policy_x=static_cast<float>(R(5))+5.0;
                    policy_y=static_cast<float>(R(4))+12.0;
                }
            } else {
                policy_x=5.0-static_cast<float>(R(10));
                policy_y=static_cast<float>(R(4))+10.0;
                policy_scale=0.3f; set_action(701); control_phase=2; return;
            }
            policy_scale=0.3f; set_action(701); control_phase=2;
        }
        if (control_phase==2) {
            if (PEER_VALUE>0) {
                if (READY) { face_opponent_and_flip_horizontal_velocity(); set_action(710); control_phase=1; return; }
            } else control_phase=1;
        }
        return;
    case 4: case 5: case 6: case 7:
        if (control_phase==0 && READY) { set_action(770); control_phase=1; return; }
        if (control_phase==1 && READY) { set_action(720); control_phase=2; return; }
        if (control_phase==2 && PEER_VALUE>0 && READY) {
            face_opponent_and_flip_horizontal_velocity();
            if (position_x<320.0f) {
                if (facing==1) { set_action(725); control_phase=1; return; }
                else { set_action(726); control_phase=1; return; }
            } else if (position_x>960.0) {
                if (facing==1) { set_action(726); control_phase=1; return; }
                else { set_action(725); control_phase=1; return; }
            } else {
                if (R(100)<=50) { set_action(725); control_phase=1; return; }
                else { set_action(726); control_phase=1; return; }
            }
        }
        return;
    case 8: case 9: case 10: case 11:
        if (control_phase==0 && READY) { set_action(730); control_phase=1; return; }
        if (current_action==731 && sequence_index==2) {
            --field_7a4; --field_7a8;
            if (field_7a4<=0) {
                float count;
                switch (g_battle_difficulty) {
                case 3: count=6.0f; break;
                case 2: count=4.0f; break;
                case 1: count=3.0f; break;
                case 0: count=1.0f; break;
                }
                if (field_7a4%30==0) {
                    if (count>static_cast<float>(field_7ac)) {
                        float const x=static_cast<float>(static_cast<float>(R(800))+240.0);
                        float const y=static_cast<float>(static_cast<float>(R(400))+100.0);
                        float params[3];
                        params[1]=static_cast<float>(R(100))+650.0;
                        for (float index=0.0f; index<12.0f; index+=1.0) {
                            params[0]=index*30.0;
                            params[2]=0.0f;
                            spawn_owned_object_via_manager(920,x,y,static_cast<unsigned char>(facing),1,reinterpret_cast<const unsigned *>(params),3);
                        }
                        ++field_7ac; dispatch_character_wave_handle(13); return;
                    } else { field_7ac=0; field_7a4=180; return; }
                }
            }
        }
        return;
    case 248: case 249: case 250: case 251:
    case 252: case 253: case 254: case 255:
        if (current_action==700) set_action(0);
        update_cpu_action_policy(); return;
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
