#include "PatchouliControlMode.hpp"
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

void Patchouli::update_control_mode()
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
        if (control_phase==1) {
            if (PEER_VALUE>0) {
                if (READY) { face_opponent_and_flip_horizontal_velocity(); set_action(710); control_phase=1; return; }
            } else control_phase=1;
        }
        if (control_phase==2 && PEER_VALUE>0 && READY) {
            face_opponent_and_flip_horizontal_velocity();
            policy_x=static_cast<float>(R(15));
            policy_y=static_cast<float>(R(4))+8.0;
            policy_scale=0.3f; set_action(701); control_phase=1; return;
        }
        return;
    case 4: case 5: case 6: case 7: {
        float params[3];
        if ((current_action==720 && sequence_index==3) || current_action==721) {
            if (word_7a6>0) --word_7a6;
            if (word_7a6==0) {
                params[0]=0.0f; params[1]=0.0f; params[2]=0.0f;
                word_7a6=-1;
                spawn_owned_object_via_manager(910,position_x,
                    static_cast<float>(position_y+100.0),static_cast<unsigned char>(facing),1,reinterpret_cast<const unsigned *>(params),3);
                dispatch_character_wave_handle(12);
            }
            --word_7a8;
            if (word_7a8<=0) {
                dispatch_character_wave_handle(12);
                float const phase=static_cast<float>(R(360));
                switch (g_battle_difficulty) {
                case 3:
                    word_7a8=300;
                    for (float n=0.0f;n<12.0f;n+=1.0) {
                        params[0]=static_cast<float>(n*30.0+phase);
                        params[1]=6.0f; params[2]=3.0f;
                        spawn_owned_object_via_manager(910,position_x,
                            static_cast<float>(position_y+100.0),static_cast<unsigned char>(facing),1,reinterpret_cast<const unsigned *>(params),3);
                    }
                    break;
                case 2:
                    word_7a8=300;
                    for (float n=0.0f;n<9.0f;n+=1.0) {
                        params[0]=static_cast<float>(n*40.0+phase);
                        params[1]=6.0f; params[2]=3.0f;
                        spawn_owned_object_via_manager(910,position_x,
                            static_cast<float>(position_y+100.0),static_cast<unsigned char>(facing),1,reinterpret_cast<const unsigned *>(params),3);
                    }
                    break;
                case 1:
                    word_7a8=300;
                    for (float n=0.0f;n<8.0f;n+=1.0) {
                        params[0]=static_cast<float>(n*45.0+phase);
                        params[1]=6.0f; params[2]=3.0f;
                        spawn_owned_object_via_manager(910,position_x,
                            static_cast<float>(position_y+100.0),static_cast<unsigned char>(facing),1,reinterpret_cast<const unsigned *>(params),3);
                    }
                    break;
                case 0:
                    word_7a8=360;
                    for (float n=0.0f;n<6.0f;n+=1.0) {
                        params[0]=static_cast<float>(n*60.0+phase);
                        params[1]=6.0f; params[2]=3.0f;
                        spawn_owned_object_via_manager(910,position_x,
                            static_cast<float>(position_y+100.0),static_cast<unsigned char>(facing),1,reinterpret_cast<const unsigned *>(params),3);
                    }
                    break;
                }
            }
        }
        if (control_phase==0 && READY) { set_action(770); control_phase=1; return; }
        if (control_phase==1 && READY) {
            face_opponent_and_flip_horizontal_velocity(); set_action(720); control_phase=2; return;
        }
        if (control_phase==2 && current_action==720 && sequence_index==3) { control_phase=3; control_delay=60; return; }
        if (control_phase==3 && control_delay<=0) { set_action(721); control_phase=4; return; }
        if (control_phase==4 && current_action==720) {
            control_delay=static_cast<short>(selector_random_roll(30)+60); control_phase=3; return;
        }
        return;
    }
    case 248: case 249: case 250: case 251:
    case 252: case 253: case 254: case 255:
        if (current_action==700) set_action(0);
        update_cpu_action_policy(); return;
    case 8: case 9: case 10: case 11: {
        if (current_action==730 && sequence_index==2) {
            ++word_7aa;
            // Native identifiers0..3 supply these; no default initialization.
            float threshold, rings, chance;
            switch (g_battle_difficulty) {
            case 3: threshold=120.0f; rings=4.0f; chance=25.0f; break;
            case 2: threshold=120.0f; rings=3.0f; chance=15.0f; break;
            case 1: threshold=120.0f; rings=2.0f; chance=10.0f; break;
            case 0: threshold=180.0f; rings=2.0f; chance=0.0f; break;
            }
            if (static_cast<float>(word_7aa)>=threshold && word_7aa%10==0) {
                if (static_cast<float>(word_7aa)==threshold) {
                    word_7ae=0;
                    work_float_0=position_x; work_float_1=static_cast<float>(position_y+100.0);
                }
                if (static_cast<float>(word_7ae)<rings) {
                    dispatch_character_wave_handle(61);
                    float const selected=static_cast<float>(R(6));
                    float params[4];
                    for (float n=0.0f;n<6.0f;n+=1.0) {
                        params[0]=static_cast<float>(n*60.0);
                        params[1]=static_cast<float>((word_7ae+1)*200.0);
                        params[2]=0.0f; params[3]=0.0f;
                        if (n==selected) params[3]=1.0f;
                        float const x=static_cast<float>(lookup_orientation_cosine_quantized_abs(-params[0])*params[1]+work_float_0);
                        float const y=static_cast<float>(lookup_orientation_sine_quantized_abs(-params[0])*params[1]+work_float_1);
                        spawn_owned_object_via_manager(920,x,y,static_cast<unsigned char>(facing),-1,reinterpret_cast<const unsigned *>(params),4);
                        if (word_7ae>=1) {
                            for (float j=0.0f;j<static_cast<float>(word_7ae);j+=1.0) {
                                float child[4];
                                child[0]=static_cast<float>(params[0]-120.0);
                                child[1]=static_cast<float>((j+1.0)*200.0);
                                if (static_cast<float>(R(100))<=chance) params[3]=1.0f;
                                spawn_owned_object_via_manager(920,
                                    static_cast<float>(lookup_orientation_cosine_quantized_abs(-child[0])*child[1]+x),
                                    static_cast<float>(lookup_orientation_sine_quantized_abs(-child[0])*child[1]+y),
                                    static_cast<unsigned char>(facing),-1,reinterpret_cast<const unsigned *>(params),4);
                            }
                        }
                    }
                    ++word_7ae;
                } else { word_7ae=0; word_7aa=0; }
            }
        }
        if (control_phase==0 && READY) { set_action(730); control_phase=1; return; }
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
