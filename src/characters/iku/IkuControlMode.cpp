#include "IkuControlMode.hpp"
#include "battle/spell/SpellRuntime.hpp"
#include <deque>
#include <math.h>
#include "characters/RosterFighters.hpp"

using namespace th105;
namespace th105 {
#define FIELD(t,o) (*reinterpret_cast<t *>(reinterpret_cast<unsigned char *>(this)+(o)))
#define I(o) FIELD(int,o)
#define S(o) FIELD(short,o)
#define C(o) FIELD(signed char,o)
#define B(o) FIELD(unsigned char,o)
#define F(o) FIELD(float,o)
#define R(n) static_cast<unsigned>(selector_random_roll(n))
#define READY (current_action==700 || current_action==0)
} // namespace th105

void Iku::update_control_mode()
{
    --control_delay;
    primary_command_flags=0; secondary_command_flags=0;
    input_horizontal=0; input_vertical=0; input_a=0; input_b=0;
    input_c=0; input_d=0; input_ab=0; input_bc=0;
    if (current_action>49 && current_action<150) {
        control_step=0; control_phase=0; cpu_input_plan=CPU_PLAN_UNSELECTED; control_delay=0; cpu_combo_roll=0;
    }
    if (current_action<=199) { control_step=0; cpu_combo_roll=0; }
    if (hand_count<1) return;
    switch (hand[0].record_id) {
    case 0: case 1: case 2: case 3:
        if (control_phase==0 && READY) {
            set_action(770); control_phase=1; return;
        }
        if (control_phase==1 && READY) {
            face_opponent_and_flip_horizontal_velocity();
            set_action(710); control_phase=2; return;
        }
        if (control_phase==2 && READY) {
            if (position_x<=640.0f) {
                policy_x=static_cast<float>(R(8))*static_cast<float>(facing);
                policy_y=static_cast<float>(R(4))+8.0;
            } else {
                policy_x=-static_cast<float>(R(8))*static_cast<float>(facing);
                policy_y=static_cast<float>(R(4))+8.0;
            }
            policy_scale=0.25f; set_action(701); control_phase=1; return;
        }
        return;
    case 4: case 5: case 6: case 7:
        if (control_phase==0 && READY) {
            set_action(770); control_phase=1; return;
        }
        if (control_phase==1 && READY) {
            face_opponent_and_flip_horizontal_velocity();
            control_step=static_cast<short>(selector_random_roll(3));
            if (g_battle_difficulty==0 || g_battle_difficulty==1) control_step=0;
            if (control_step==0) {
                policy_x=2.0-static_cast<float>(R(8));
                policy_y=static_cast<float>(R(4))+8.0;
                policy_scale=0.25f; set_action(701); control_phase=2; return;
            }
            if (control_step==1) {
                float const vy=static_cast<float>(static_cast<float>(R(4))+8.0);
                policy_y=vy;
                policy_scale=0.25f;
                float const delta=attack_state.opponent->position_x-position_x;
                float const distance=static_cast<float>(fabs(static_cast<double>(delta)));
                policy_x=distance/((vy*2)*4.0);
                policy_x=static_cast<float>(static_cast<unsigned>(selector_random_roll(6)-3))+policy_x;
                if (policy_x>=10.0f) policy_x=10.0f;
                if (policy_x<=-10.0f) policy_x=-10.0f;
                set_action(701); control_phase=2; return;
            }
            if (control_step==2) {
                if (position_x<=640.0f) {
                    policy_x=static_cast<float>(R(8))*static_cast<float>(facing);
                    policy_y=static_cast<float>(R(4))+8.0;
                } else {
                    policy_x=-static_cast<float>(R(8))*static_cast<float>(facing);
                    policy_y=static_cast<float>(R(4))+8.0;
                }
                policy_scale=0.25f; set_action(701); control_phase=2; return;
            }
        }
        if (control_phase==2 && READY) { set_action(720); control_phase=1; }
        return;
    case 8: case 9: case 10: case 11:
        if (control_phase==0 && READY) { set_action(770); control_phase=1; return; }
        if (control_phase==1 && READY) set_action(730);
        return;
    case 248: case 249: case 250: case 251:
    case 252: case 253: case 254: case 255:
        if (current_action==700) set_action(FighterStand);
        update_cpu_action_policy();
        return;
    case 12: case 13: case 14: case 15: {
        if (control_phase==0) {
            if (READY) { control_phase=1; set_action(740); return; }
            melee_invulnerable_time=2; bullet_invulnerable_time=2;
        }
        if (control_phase!=1) return;
        // The native switch supplies these only for identifiers 0..3.
        int period, burst_period;
        float count;
        switch (g_battle_difficulty) {
        case 3: count=12.0f; burst_period=120; period=240; break;
        case 2: count=12.0f; burst_period=130; period=300; break;
        case 1: count=10.0f; burst_period=140; period=300; break;
        case 0: count=10.0f; burst_period=150; period=300; break;
        }
        ++story_storm_tick;
        float params[3];
        if (story_storm_tick%period==0 && g_battle_difficulty!=0) {
            dispatch_character_wave_handle(0);
            float const phase=static_cast<float>(R(30));
            for (float n=0.0f;n<count;n+=1.0) {
                params[0]=static_cast<float>(n*(360.0/count)+phase);
                params[1]=4.0f; params[2]=0.0f;
                spawn_owned_object_via_manager(930,position_x,
                    static_cast<float>(position_y+100.0),static_cast<unsigned char>(facing),1,reinterpret_cast<const unsigned *>(params),3);
            }
            if (g_battle_difficulty==3) {
                for (float n=0.0f;n<count;n+=1.0) {
                    params[0]=static_cast<float>(n*(360.0/count)+phase+180.0/count);
                    params[1]=6.0f; params[2]=0.0f;
                    spawn_owned_object_via_manager(930, position_x,
                                                   static_cast<float>(position_y + 100.0),
                                                   static_cast<unsigned char>(facing), 1,
                                                   reinterpret_cast<const unsigned *>(params), 3);
                }
            }
        }
        if (story_storm_tick % burst_period == 60) {
            params[0] = 0.0f;
            params[1] = 0.0f;
            params[2] = 4.0f;
            storm_burst_next_shot = 1;
            storm_burst_tick = 0;
            spawn_owned_object_via_manager(930,position_x,
                static_cast<float>(position_y+100.0),static_cast<unsigned char>(facing),1,reinterpret_cast<const unsigned *>(params),3);
        }
        if (storm_burst_next_shot>0) {
            float limit;
            switch (g_battle_difficulty) {
            case 3: limit=8.0f; break;
            case 2: limit=7.0f; break;
            case 1: limit=6.0f; break;
            case 0: limit=4.0f; break;
            }
            if (storm_burst_tick % 4 == 0) {
                params[0]=static_cast<float>(R(360));
                params[1]=static_cast<float>(R(480))+20.0;
                params[2]=2.0f;
                spawn_owned_object_via_manager(930,
                    static_cast<float>(lookup_orientation_cosine_quantized_abs(-params[0])*params[1]*static_cast<float>(facing)+position_x),
                    static_cast<float>(lookup_orientation_cosine_quantized_abs(-params[0])*params[1]+position_y+100.0),
                    static_cast<unsigned char>(facing),1,reinterpret_cast<const unsigned *>(params),3);
                ++storm_burst_next_shot;
            }
            if (static_cast<float>(storm_burst_next_shot - 1) > limit)
                storm_burst_next_shot = 0;
            ++storm_burst_tick;
        }
        return;
    }
    }
}

namespace th105 {
#undef READY
#undef R
#undef F
#undef B
#undef C
#undef S
#undef I
#undef FIELD
}
