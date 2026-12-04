#include "SuikaControlMode.hpp"
#include <stdlib.h>
namespace th105 {
#define R(n) static_cast<unsigned>(selector_random_roll(n))
#define READY (field_13c==700 || field_13c==0)
#define FRONT (*reinterpret_cast<SuikaControlSequenceView *>(reinterpret_cast<unsigned char *>(this)+0x55C)->at(0))

static __forceinline void publish_launch_motion(SuikaControlModeView &fighter, short phase)
{
    fighter.field_788 = 0.5f;
    fighter.set_action(701);
    fighter.field_76a = phase;
}

void SuikaControlModeView::update_control_mode()
{
    --field_768;
    field_724=0; field_728=0;
    field_6b4=0; field_6b8=0; field_6bc=0; field_6c0=0;
    field_6c4=0; field_6c8=0; field_6cc=0; field_6d0=0;
    if (field_13c>49 && field_13c<150) {
        field_76c=0; field_76a=0; field_766=0; field_768=0; field_764=0;
    }
    if (field_13c<=199) { field_76c=0; field_764=0; }
    if (field_13c>=50 && field_13c<=149 && field_113!=255) field_113=255;
    if (field_55a<1) return;
    switch (FRONT) {
    case 0: case 1: case 2: case 3:
        if (field_76a==0 && READY) { set_action(770); field_76a=1; return; }
        if (field_76a==1 && field_170->field_174>0 && READY) {
            face_opponent_and_flip_horizontal_velocity(); set_action(710); field_76a=2; return;
        }
        if (field_76a==2 && field_170->field_174>0 && READY) {
            face_opponent_and_flip_horizontal_velocity();
            if (field_0ec<320.0f) {
                if (field_104==1) {
                    field_780=static_cast<float>(R(5))+5.0;
                    field_784=static_cast<float>(R(4))+8.0;
                    publish_launch_motion(*this, 3);
                } else {
                    field_780=-5.0-static_cast<float>(R(5));
                    field_784=static_cast<float>(R(4))+8.0;
                    publish_launch_motion(*this, 3);
                }
            } else if (field_0ec>960.0) {
                if (field_104==1) {
                    field_780=-5.0-static_cast<float>(R(5));
                    field_784=static_cast<float>(R(4))+8.0;
                    publish_launch_motion(*this, 3);
                } else {
                    field_780=static_cast<float>(R(5))+5.0;
                    field_784=static_cast<float>(R(4))+8.0;
                    publish_launch_motion(*this, 3);
                }
            } else {
                field_780=5.0-static_cast<float>(R(10));
                field_784=static_cast<float>(R(4))+8.0;
                publish_launch_motion(*this, 3);
                return;
            }
        }
        if (field_76a==3 && field_170->field_174>0 && READY) {
            face_opponent_and_flip_horizontal_velocity(); set_action(711); field_76a=4; return;
        }
        if (field_76a==4 && field_170->field_174>0 && READY) {
            face_opponent_and_flip_horizontal_velocity();
            if (field_0ec<320.0f) {
                if (field_104==1) {
                    field_780=static_cast<float>(R(5))+5.0;
                    field_784=static_cast<float>(R(4))+12.0;
                    publish_launch_motion(*this, 1);
                    return;
                } else {
                    field_780=-5.0-static_cast<float>(R(5));
                    field_784=static_cast<float>(R(4))+12.0;
                    publish_launch_motion(*this, 1);
                    return;
                }
            } else if (field_0ec>960.0) {
                if (field_104==1) {
                    field_780=-5.0-static_cast<float>(R(5));
                    field_784=static_cast<float>(R(4))+12.0;
                    publish_launch_motion(*this, 1);
                    return;
                } else {
                    field_780=static_cast<float>(R(5))+5.0;
                    field_784=static_cast<float>(R(4))+12.0;
                    publish_launch_motion(*this, 1);
                    return;
                }
            } else {
                field_780=5.0-static_cast<float>(R(10));
                field_784=static_cast<float>(R(4))+10.0;
                publish_launch_motion(*this, 1);
                return;
            }
        }
        return;
    case 4: case 5: case 6: case 7:
        if (field_76a==0 && READY) { set_action(770); field_76a=1; return; }
        if (field_76a==1 && field_170->field_174>0 && READY) {
            face_opponent_and_flip_horizontal_velocity(); set_action(720); field_76a=2; return;
        }
        if (field_76a==2 && field_170->field_174>0 && READY) {
            face_opponent_and_flip_horizontal_velocity();
            if (field_0ec<320.0f) {
                if (field_104==1) {
                    field_780=static_cast<float>(R(5))+10.0;
                    field_784=static_cast<float>(R(4))+10.0;
                    publish_launch_motion(*this, 1);
                    return;
                } else {
                    field_780=-10.0-static_cast<float>(R(5));
                    field_784=static_cast<float>(R(4))+10.0;
                    publish_launch_motion(*this, 1);
                    return;
                }
            } else if (field_0ec>960.0) {
                if (field_104==1) {
                    field_780=-10.0-static_cast<float>(R(5));
                    field_784=static_cast<float>(R(4))+10.0;
                    publish_launch_motion(*this, 1);
                    return;
                } else {
                    field_780=static_cast<float>(R(5))+10.0;
                    field_784=static_cast<float>(R(4))+10.0;
                    publish_launch_motion(*this, 1);
                    return;
                }
            } else {
                field_780=10.0-static_cast<float>(R(20));
                field_784=static_cast<float>(R(4))+12.0;
                publish_launch_motion(*this, 1);
                return;
            }
        }
        return;
    case 8: case 9: case 10: case 11:
        if (field_76a==0 && READY) { set_action(770); field_76a=1; return; }
        if (field_76a==1 && READY) {
            face_opponent_and_flip_horizontal_velocity(); set_action(730); field_76a=2; return;
        }
        if (field_76a==2 && field_170->field_174>0 && field_13c==730 && field_13e==1 && field_768<=0) {
            face_opponent_and_flip_horizontal_velocity();
            if (R(100)<50) {
                set_sequence(2); field_76a=3; field_768=static_cast<short>(selector_random_roll(60)+60); return;
            } else {
                set_sequence(3); field_180=0; field_184=1; field_76a=4; return;
            }
        }
        if (field_76a==3 && field_768<=0 && field_13e==2) {
            face_opponent_and_flip_horizontal_velocity(); set_sequence(1); field_0f4=0.0f; field_76a=5;
            if (R(100)<=20) {
                set_sequence(3); field_180=0; field_184=1; field_76a=4;
            }
            return;
        }
        if (field_76a==4 && field_13c==730 && field_13e==1) {
            field_76a=5;
            if (R(100)<20) {
                set_sequence(2); field_76a=3; field_768=static_cast<short>(selector_random_roll(60)+60); return;
            }
        }
        if (field_76a==5) {
            face_opponent_and_flip_horizontal_velocity();
            if (field_170->field_0f0>=200.0 && abs(static_cast<int>(field_0ec-field_170->field_0ec<=350.0)) && R(100)<=80) {
                field_76a=2;
                set_sequence(9);
                zero_velocity_acceleration();
                return;
            }
            field_76a=2;
            set_sequence(7);
            zero_velocity_acceleration();
            return;
        }
        return;
    case 12: case 13: case 14: case 15:
        if (field_76a==0 && READY) { set_action(770); field_76a=1; return; }
        if (field_76a==1 && READY) { field_76a=1; set_action(740); return; }
        return;
    case 248: case 249: case 250: case 251:
    case 252: case 253: case 254: case 255:
        if (field_13c==700) set_action(0);
        update_cpu_action_policy(); return;
    case 16: case 17: case 18: case 19:
        if (field_76a==0 && READY) { set_action(770); break; }
        if (field_76a==1 && READY) { field_76a=2; set_action(750); return; }
        if (field_76a==2 && field_170->field_174>0 && READY) {
            face_opponent_and_flip_horizontal_velocity();
            if (field_0ec<320.0f) {
                if (field_104==1) {
                    field_780=static_cast<float>(R(5))+3.0;
                    field_784=static_cast<float>(R(4))+10.0;
                    publish_launch_motion(*this, 1);
                    return;
                } else {
                    field_780=-3.0-static_cast<float>(R(5));
                    field_784=static_cast<float>(R(4))+10.0;
                    publish_launch_motion(*this, 1);
                    return;
                }
            } else if (field_0ec>960.0) {
                if (field_104==1) {
                    field_780=-3.0-static_cast<float>(R(5));
                    field_784=static_cast<float>(R(4))+10.0;
                    publish_launch_motion(*this, 1);
                    return;
                } else {
                    field_780=static_cast<float>(R(5))+3.0;
                    field_784=static_cast<float>(R(4))+10.0;
                    publish_launch_motion(*this, 1);
                    return;
                }
            } else {
                field_780=6.0-static_cast<float>(R(12));
                field_784=static_cast<float>(R(4))+12.0;
                publish_launch_motion(*this, 1);
                return;
            }
        }
        return;
    default: return;
    }
    field_76a = 1;
}
#undef FRONT
#undef READY
#undef R
}
