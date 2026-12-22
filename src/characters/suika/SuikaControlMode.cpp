#include "SuikaControlMode.hpp"
#include "battle/spell/SpellRuntime.hpp"
#include <deque>
#include <stdlib.h>
#include "characters/RosterFighters.hpp"

using namespace th105;
namespace th105 {
#define R(n) static_cast<unsigned>(selector_random_roll(n))
#define READY (current_action==700 || current_action==0)

static __forceinline void publish_launch_motion(Suika &fighter, short phase)
{
    fighter.policy_scale = 0.5f;
    fighter.set_action(701);
    fighter.control_phase = phase;
}

} // namespace th105

void Suika::update_control_mode()
{
    --control_delay;
    primary_command_flags=0; secondary_command_flags=0;
    input_horizontal=0; input_vertical=0; input_a=0; input_b=0;
    input_c=0; input_d=0; input_ab=0; input_bc=0;
    if (current_action > FighterLastBeforeHitReaction && current_action < FighterStandingGuardFirst) {
        control_step=0; control_phase=0; cpu_input_plan=CPU_PLAN_UNSELECTED; control_delay=0; cpu_combo_roll=0;
    }
    if (current_action<=FighterGuardOrRecoveryEnd - 1) { control_step=0; cpu_combo_roll=0; }
    if (current_action >= FighterHitReactionFirst && current_action <= FighterHitReactionLast && color_alpha!=255) color_alpha=255;
    if (hand_count<1) return;
    switch (hand[0].record_id) {
    case 0: case 1: case 2: case 3:
        if (control_phase==0 && READY) { set_action(770); control_phase=1; return; }
        if (control_phase==1 && attack_state.opponent->attack_state.health>0 && READY) {
            face_opponent_and_flip_horizontal_velocity(); set_action(710); control_phase=2; return;
        }
        if (control_phase==2 && attack_state.opponent->attack_state.health>0 && READY) {
            face_opponent_and_flip_horizontal_velocity();
            if (position_x<320.0f) {
                if (facing==1) {
                    policy_x=static_cast<float>(R(5))+5.0;
                    policy_y=static_cast<float>(R(4))+8.0;
                    publish_launch_motion(*this, 3);
                } else {
                    policy_x=-5.0-static_cast<float>(R(5));
                    policy_y=static_cast<float>(R(4))+8.0;
                    publish_launch_motion(*this, 3);
                }
            } else if (position_x>960.0) {
                if (facing==1) {
                    policy_x=-5.0-static_cast<float>(R(5));
                    policy_y=static_cast<float>(R(4))+8.0;
                    publish_launch_motion(*this, 3);
                } else {
                    policy_x=static_cast<float>(R(5))+5.0;
                    policy_y=static_cast<float>(R(4))+8.0;
                    publish_launch_motion(*this, 3);
                }
            } else {
                policy_x=5.0-static_cast<float>(R(10));
                policy_y=static_cast<float>(R(4))+8.0;
                publish_launch_motion(*this, 3);
                return;
            }
        }
        if (control_phase==3 && attack_state.opponent->attack_state.health>0 && READY) {
            face_opponent_and_flip_horizontal_velocity(); set_action(711); control_phase=4; return;
        }
        if (control_phase==4 && attack_state.opponent->attack_state.health>0 && READY) {
            face_opponent_and_flip_horizontal_velocity();
            if (position_x<320.0f) {
                if (facing==1) {
                    policy_x=static_cast<float>(R(5))+5.0;
                    policy_y=static_cast<float>(R(4))+12.0;
                    publish_launch_motion(*this, 1);
                    return;
                } else {
                    policy_x=-5.0-static_cast<float>(R(5));
                    policy_y=static_cast<float>(R(4))+12.0;
                    publish_launch_motion(*this, 1);
                    return;
                }
            } else if (position_x>960.0) {
                if (facing==1) {
                    policy_x=-5.0-static_cast<float>(R(5));
                    policy_y=static_cast<float>(R(4))+12.0;
                    publish_launch_motion(*this, 1);
                    return;
                } else {
                    policy_x=static_cast<float>(R(5))+5.0;
                    policy_y=static_cast<float>(R(4))+12.0;
                    publish_launch_motion(*this, 1);
                    return;
                }
            } else {
                policy_x=5.0-static_cast<float>(R(10));
                policy_y=static_cast<float>(R(4))+10.0;
                publish_launch_motion(*this, 1);
                return;
            }
        }
        return;
    case 4: case 5: case 6: case 7:
        if (control_phase==0 && READY) { set_action(770); control_phase=1; return; }
        if (control_phase==1 && attack_state.opponent->attack_state.health>0 && READY) {
            face_opponent_and_flip_horizontal_velocity(); set_action(720); control_phase=2; return;
        }
        if (control_phase==2 && attack_state.opponent->attack_state.health>0 && READY) {
            face_opponent_and_flip_horizontal_velocity();
            if (position_x<320.0f) {
                if (facing==1) {
                    policy_x=static_cast<float>(R(5))+10.0;
                    policy_y=static_cast<float>(R(4))+10.0;
                    publish_launch_motion(*this, 1);
                    return;
                } else {
                    policy_x=-10.0-static_cast<float>(R(5));
                    policy_y=static_cast<float>(R(4))+10.0;
                    publish_launch_motion(*this, 1);
                    return;
                }
            } else if (position_x>960.0) {
                if (facing==1) {
                    policy_x=-10.0-static_cast<float>(R(5));
                    policy_y=static_cast<float>(R(4))+10.0;
                    publish_launch_motion(*this, 1);
                    return;
                } else {
                    policy_x=static_cast<float>(R(5))+10.0;
                    policy_y=static_cast<float>(R(4))+10.0;
                    publish_launch_motion(*this, 1);
                    return;
                }
            } else {
                policy_x=10.0-static_cast<float>(R(20));
                policy_y=static_cast<float>(R(4))+12.0;
                publish_launch_motion(*this, 1);
                return;
            }
        }
        return;
    case 8: case 9: case 10: case 11:
        if (control_phase==0 && READY) { set_action(770); control_phase=1; return; }
        if (control_phase==1 && READY) {
            face_opponent_and_flip_horizontal_velocity(); set_action(730); control_phase=2; return;
        }
        if (control_phase == 2 && attack_state.opponent->attack_state.health > 0 &&
            current_action == 730 && sequence_index == 1 && control_delay <= 0) {
            face_opponent_and_flip_horizontal_velocity();
            if (R(100)<50) {
                select_sequence(2); control_phase=3; control_delay=static_cast<short>(selector_random_roll(60)+60); return;
            } else {
                select_sequence(3); attack_state.collision_result=0; attack_state.remaining_hits=1; control_phase=4; return;
            }
        }
        if (control_phase==3 && control_delay<=0 && sequence_index==2) {
            face_opponent_and_flip_horizontal_velocity(); select_sequence(1); velocity_x=0.0f; control_phase=5;
            if (R(100)<=20) {
                select_sequence(3); attack_state.collision_result=0; attack_state.remaining_hits=1; control_phase=4;
            }
            return;
        }
        if (control_phase==4 && current_action==730 && sequence_index==1) {
            control_phase=5;
            if (R(100)<20) {
                select_sequence(2); control_phase=3; control_delay=static_cast<short>(selector_random_roll(60)+60); return;
            }
        }
        if (control_phase==5) {
            face_opponent_and_flip_horizontal_velocity();
            if (attack_state.opponent->position_y >= 200.0 &&
                abs(static_cast<int>(position_x - attack_state.opponent->position_x <= 350.0)) &&
                R(100) <= 80) {
                control_phase=2;
                select_sequence(9);
                zero_velocity_acceleration();
                return;
            }
            control_phase=2;
            select_sequence(7);
            zero_velocity_acceleration();
            return;
        }
        return;
    case 12: case 13: case 14: case 15:
        if (control_phase==0 && READY) { set_action(770); control_phase=1; return; }
        if (control_phase==1 && READY) { control_phase=1; set_action(740); return; }
        return;
    case 248: case 249: case 250: case 251:
    case 252: case 253: case 254: case 255:
        if (current_action==700) set_action(FighterStand);
        update_cpu_action_policy(); return;
    case 16: case 17: case 18: case 19:
        if (control_phase==0 && READY) { set_action(770); break; }
        if (control_phase==1 && READY) { control_phase=2; set_action(750); return; }
        if (control_phase==2 && attack_state.opponent->attack_state.health>0 && READY) {
            face_opponent_and_flip_horizontal_velocity();
            if (position_x<320.0f) {
                if (facing==1) {
                    policy_x=static_cast<float>(R(5))+3.0;
                    policy_y=static_cast<float>(R(4))+10.0;
                    publish_launch_motion(*this, 1);
                    return;
                } else {
                    policy_x=-3.0-static_cast<float>(R(5));
                    policy_y=static_cast<float>(R(4))+10.0;
                    publish_launch_motion(*this, 1);
                    return;
                }
            } else if (position_x>960.0) {
                if (facing==1) {
                    policy_x=-3.0-static_cast<float>(R(5));
                    policy_y=static_cast<float>(R(4))+10.0;
                    publish_launch_motion(*this, 1);
                    return;
                } else {
                    policy_x=static_cast<float>(R(5))+3.0;
                    policy_y=static_cast<float>(R(4))+10.0;
                    publish_launch_motion(*this, 1);
                    return;
                }
            } else {
                policy_x=6.0-static_cast<float>(R(12));
                policy_y=static_cast<float>(R(4))+12.0;
                publish_launch_motion(*this, 1);
                return;
            }
        }
        return;
    default: return;
    }
    control_phase = 1;
}

namespace th105 {
#undef READY
#undef R
}
