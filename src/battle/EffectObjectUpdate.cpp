#include "battle/EffectObjectState.hpp"
namespace th105 {
unsigned __cdecl mt19937_next_u32();
int __cdecl selector_random_roll(int limit);
float __cdecl lookup_orientation_sine(int angle);
extern int g_weather;
extern short g_weather_timer;
// Pointer-only EffectObject runtime view; never instantiated or allocated.
struct EffectObjectUpdateView : EffectObjectState {
    void update_659aa0();
    void emit_fighter_effect_433cc0(int id, float x, float y, int facing, int layer);
    void dispatch_indexed_event_member(unsigned id);
    unsigned char advance_frame_and_dispatch();
};
struct EffectObjectMotionView { void set_components(float angle, float magnitude); };
#define MOTION reinterpret_cast<EffectObjectMotionView *>(reinterpret_cast<unsigned char *>(this)+4)
#define R(n) static_cast<unsigned>(selector_random_roll(n))
#define RF(n) static_cast<float>(R(n))
#define MT(n) (mt19937_next_u32() % (n##u))
#define EMIT(id,layer) emit_fighter_effect_433cc0(id,position_x,position_y,static_cast<unsigned char>(facing),layer)
#define BURST(count,id) { for (int repeat=count; repeat!=0; --repeat) { EMIT(id,1); } }
#define PAIRS(count) { for (int repeat=count; repeat!=0; --repeat) { EMIT(102,1); EMIT(103,1); } }
#define FINISH { if (advance_frame_and_dispatch()) --state_158; return; }
#define KILL { --state_158; return; }
void EffectObjectUpdateView::update_659aa0()
{
    short action = current_action;
    switch (action) {
    case 1:
        if (sequence_time == 0) {
            rotation_z = static_cast<float>(MT(360));
            BURST(4,101);
        }
        FINISH;
    case 2:
        if (sequence_time == 0) {
            rotation_z = static_cast<float>(MT(360));
            BURST(6,101);
            PAIRS(3);
        }
        FINISH;
    case 3:
        if (sequence_time == 0) {
            rotation_z = static_cast<float>(MT(360));
            EMIT(100,1);
            BURST(8,101);
            PAIRS(6);
        }
        FINISH;
    case 4:
        if (sequence_time == 0) {
            rotation_z = static_cast<float>(MT(360));
            EMIT(104,1);
            BURST(10,101);
            PAIRS(6);
        }
        FINISH;
    case 5:
        if (sequence_time == 0) {
            rotation_z = static_cast<float>(MT(360));
            BURST(4,101);
        }
        FINISH;
    case 6:
        if (sequence_time == 0) {
            rotation_z = static_cast<float>(MT(360));
            BURST(6,101);
            PAIRS(3);
        }
        FINISH;
    case 7:
        if (sequence_time == 0) {
            rotation_z = static_cast<float>(MT(360));
            EMIT(100,1);
            BURST(8,101);
            PAIRS(3);
        }
        scale_x += 0.1f; scale_y = scale_x;
        FINISH;
    case 8:
        if (sequence_time == 0) {
            rotation_z = static_cast<float>(MT(360));
            EMIT(100,1);
            BURST(10,101);
            PAIRS(5);
        }
        scale_x += 0.1f; scale_y = scale_x;
        FINISH;
    case 9:
        if (sequence_time == 0) {
            const double angle = static_cast<float>(MT(40)) - 20.0;
            rotation_z = static_cast<float>(angle);
        }
        FINISH;
    case 10:
        if (sequence_time == 0) rotation_z = static_cast<float>(static_cast<float>(MT(40)) - 20.0);
        FINISH;
    case 11:
        if (sequence_time == 0) rotation_z = static_cast<float>(static_cast<float>(MT(40)) - 20.0);
        FINISH;
    case 12:
        if (sequence_time == 0) rotation_z = static_cast<float>(static_cast<float>(MT(40)) - 20.0);
        FINISH;
    case 13:
        if (sequence_time == 0) { EMIT(105,1); rotation_z=static_cast<float>(MT(360)); BURST(4,102); }
        FINISH;
    case 14:
        if (sequence_time == 0) { rotation_z=static_cast<float>(MT(360)); EMIT(106,1); BURST(6,102); }
        FINISH;
    case 15:
        if (sequence_time == 0) rotation_z=static_cast<float>(MT(360));
        break;
    case 16:
        if (sequence_time == 0) rotation_z=static_cast<float>(MT(360));
        break;
    case 38:
        if (sequence_time == 0) rotation_z=static_cast<float>(MT(360));
        break;
    case 50:
        if (sequence_time == 0) { BURST(4,101); }
        FINISH;
    case 51:
        if (sequence_time == 0) { BURST(4,103); }
        FINISH;
    case 52:
        if (sequence_time == 0) { dispatch_indexed_event_member(37); BURST(3,101); }
        FINISH;
    case 53: {
        if (sequence_time == 0) {
            dispatch_indexed_event_member(38); EMIT(104,1);
            BURST(16,101); PAIRS(8); BURST(3,200); BURST(6,201);
        }
        unsigned char alpha=color_alpha;
        rotation_z += 5.0; scale_x += 0.3f; scale_y += 0.3f;
        if (alpha <= 10) KILL;
        color_alpha=alpha-10; color_red-=10; color_green-=10;
        FINISH;
    }
    case 54: {
        if (sequence_time == 0) { dispatch_indexed_event_member(25); EMIT(104,1); BURST(8,101); PAIRS(4); }
        scale_x+=0.3f; scale_y+=0.3f;
        if (color_alpha<=10) KILL;
        color_alpha-=10;
        FINISH;
    }
    case 58: case 59: {
        unsigned char alpha=color_alpha;
        scale_x+=0.4f; scale_y=scale_x;
        if (alpha>20) color_alpha=alpha-20; else --state_158;
        FINISH;
    }
    case 61:
        if (sequence_time==0) dispatch_indexed_event_member(43);
        scale_x+=0.3f; scale_y+=0.3f;
        if (color_alpha<=20) KILL;
        color_alpha-=20; color_red-=20; color_green-=20;
        FINISH;
    case 62: {
        if (sequence_time==0) { dispatch_indexed_event_member(45); EMIT(113,1); }
        unsigned char alpha=color_alpha;
        scale_x+=0.2f; scale_y+=0.2f;
        if (alpha<=25) KILL;
        color_alpha=alpha-25; color_red-=25; color_green-=25;
        FINISH;
    }
    case 63:
        if (sequence_time==0) { dispatch_indexed_event_member(43); EMIT(60,-1); }
        scale_x+=0.1f; scale_y+=0.15f;
        FINISH;
    case 64: {
        if (sequence_time==0) { dispatch_indexed_event_member(50); EMIT(104,1); BURST(16,101); PAIRS(8); }
        scale_x+=0.3f; scale_y+=0.3f;
        if (color_alpha<=10) KILL;
        color_alpha-=10;
        FINISH;
    }
    case 65: {
        if (sequence_time==0) { EMIT(104,1); BURST(16,101); PAIRS(8); }
        scale_x+=0.3f; scale_y+=0.3f;
        if (color_alpha<=10) KILL;
        color_alpha-=10;
        FINISH;
    }
    case 66: {
        if (sequence_time==0) { EMIT(104,1); BURST(16,101); PAIRS(8); }
        scale_x+=0.3f; scale_y+=0.3f;
        if (color_alpha<=10) KILL;
        color_alpha-=10;
        FINISH;
    }
    case 67: {
        if (sequence_time==0) { EMIT(104,1); BURST(16,101); PAIRS(8); }
        scale_x+=0.3f; scale_y+=0.3f;
        if (color_alpha<=10) KILL;
        color_alpha-=10;
        FINISH;
    }
    case 68: {
        if (sequence_time==0) { EMIT(104,1); BURST(16,101); PAIRS(8); }
        scale_x+=0.3f; scale_y+=0.3f;
        if (color_alpha<=10) KILL;
        color_alpha-=10;
        FINISH;
    }
    case 69: {
        if (sequence_time==0) dispatch_indexed_event_member(35);
        unsigned char alpha=color_alpha;
        scale_x+=0.3f; scale_y+=0.3f;
        if (alpha<=15) KILL;
        rotation_z-=25.0; color_alpha=alpha-15; color_green-=15; color_blue-=15;
        break;
    }
    case 70: {
        if (sequence_time==0) dispatch_indexed_event_member(53);
        unsigned char alpha=color_alpha;
        scale_x+=0.3f; scale_y+=0.3f;
        if (alpha<=15) KILL;
        rotation_z-=25.0; color_alpha=alpha-15; color_green-=15; color_blue-=15;
        break;
    }
    case 71:
        if (sequence_time==0) dispatch_indexed_event_member(54);
        if (frame_index==0) { scale_x*=0.8f; scale_y=scale_x; }
        if (frame_index==1) {
            unsigned char alpha=color_alpha;
            scale_x+=0.3f; scale_y=scale_x; rotation_z-=25.0;
            if (alpha<=15) KILL;
            color_alpha=alpha-15; color_blue-=15;
        }
        FINISH;
    case 100:
        scale_x+=0.5; scale_y=scale_x;
        if (color_alpha>20) { color_alpha-=20; color_red-=20; color_green-=20; }
        else --state_158;
        FINISH;
    case 101:
        velocity_y-=1.0;
        position_x=velocity_x+position_x;
        position_y=position_y+velocity_y;
        if (velocity_y<0.0 && position_y<0.0 && MT(100)<15)
            velocity_y=static_cast<float>(-velocity_y*0.5);
        if (color_alpha<=20) KILL;
        color_alpha-=20; color_red-=20; color_green-=20;
        scale_x*=0.8f; scale_y=scale_x;
        if (scale_x<=0.0) KILL;
        FINISH;
    case 102: case 103: {
        unsigned char alpha=color_alpha;
        position_x=static_cast<float>(facing*velocity_x+position_x);
        position_y=velocity_y+position_y;
        if (alpha>10) color_alpha=alpha-10; else --state_158;
        scale_y*=0.98f; scale_x+=0.05f;
        FINISH;
    }
    case 104:
        scale_x+=1.25; scale_y=scale_x;
        if (color_alpha>20) { color_alpha-=20; color_red-=20; color_green-=20; }
        else --state_158;
        FINISH;
    case 105: {
        unsigned char alpha=color_alpha;
        scale_x+=0.15f; scale_y=scale_x;
        if (alpha>15) { color_alpha=alpha-15; color_red-=15; color_green-=15; }
        else --state_158;
        FINISH;
    }
    case 60: case 106:
        scale_x+=0.4f; scale_y=scale_x;
        if (color_alpha>20) { color_alpha-=20; color_red-=20; color_green-=20; }
        else --state_158;
        FINISH;
    case 112: case 137: {
        EffectObjectContextState *context=context_164;
        if (!context) KILL;
        position_x=context->position_x;
        position_y=static_cast<float>(context->position_y+100.0);
        if (action==112) rotation_z+=1.0; else rotation_z-=1.0;
        scale_x-=0.3f; scale_y-=0.3f;
        if (scale_x<1.0) { scale_x=1.0f; scale_y=1.0f; }
        if (frame_index==0 && (context->value_4a2<100 || context->current_action==99)) {
            frame_index=1; frame_timer=0; return;
        }
        if (frame_index==1) {
            if (color_alpha<=20) KILL;
            color_alpha-=20; color_red-=20; color_green-=20;
        }
        FINISH;
    }
    case 113: {
        unsigned char alpha=color_alpha;
        scale_x+=0.4f; scale_y+=0.4f;
        if (alpha<=15) KILL;
        color_alpha=alpha-15; color_red-=15; color_green-=15;
        FINISH;
    }
    case 115:
        if (sequence_time==0) { rotation_z=static_cast<float>(MT(360)); scale_x=2.0f; scale_y=2.0f; }
        rotation_z+=2.0;
        if (frame_index==41) {
            if (color_alpha<5) KILL;
            color_alpha-=5;
        }
        FINISH;
    case 123:
        if (sequence_time==0) velocity_y=-10.0f;
        if (color_alpha<15) KILL;
        color_alpha-=15; color_red-=15; color_green-=15;
        position_y=velocity_y+position_y;
        FINISH;
    case 124:
        if (sequence_time==0) velocity_x=-10.0f;
        if (color_alpha<15) KILL;
        color_alpha-=15; color_red-=15; color_green-=15;
        position_x=facing*velocity_x+position_x;
        FINISH;
    case 125: {
        unsigned char alpha=color_alpha;
        scale_x+=0.2f; scale_y=scale_x;
        if (alpha<25) KILL;
        color_alpha=alpha-25; color_red-=25; color_green-=25;
        FINISH;
    }
    case 126: FINISH;
    case 127: FINISH;
    case 128: FINISH;
    case 129: FINISH;
    case 131: {
        int time=sequence_time;
        if (time==0) velocity_y=20.0f;
        velocity_y-=1.0;
        if (velocity_y<1.0) velocity_y=1.0f;
        scale_x+=0.1f;
        if (scale_x>1.0) scale_x=1.0f;
        scale_y=scale_x;
        if (time>=60) {
            if (color_alpha<=15) KILL;
            color_alpha-=15;
        }
        position_y=velocity_y+position_y;
        FINISH;
    }
    case 132: {
        int time=sequence_time;
        if (time==0) velocity_y=20.0f;
        velocity_y-=1.0;
        if (velocity_y<1.0) velocity_y=1.0f;
        scale_x+=0.1f;
        if (scale_x>1.0) scale_x=1.0f;
        scale_y=scale_x;
        if (time>=60) {
            if (color_alpha<=15) KILL;
            color_alpha-=15;
        }
        position_y=velocity_y+position_y;
        FINISH;
    }
    case 133: {
        int time=sequence_time;
        if (time==0) velocity_y=20.0f;
        velocity_y-=1.0;
        if (velocity_y<1.0) velocity_y=1.0f;
        scale_x+=0.1f;
        if (scale_x>1.0) scale_x=1.0f;
        scale_y=scale_x;
        if (time>=60) {
            if (color_alpha<=15) KILL;
            color_alpha-=15;
        }
        position_y=velocity_y+position_y;
        FINISH;
    }
    case 134: {
        int time=sequence_time;
        if (time==0) velocity_y=20.0f;
        velocity_y-=1.0;
        if (velocity_y<1.0) velocity_y=1.0f;
        scale_x+=0.1f;
        if (scale_x>1.0) scale_x=1.0f;
        scale_y=scale_x;
        if (time>=60) {
            if (color_alpha<=15) KILL;
            color_alpha-=15;
        }
        position_y=velocity_y+position_y;
        FINISH;
    }
    case 136:
        scale_x-=0.005f; scale_y+=0.02f; position_y+=15.0;
        color_alpha=static_cast<unsigned char>(lookup_orientation_sine(6*sequence_time)*255.0);
        if (6*sequence_time>=180) KILL;
        FINISH;
    case 140: {
        unsigned char alpha=color_alpha;
        scale_x=static_cast<float>(state_170*0.5+scale_x);
        state_170*=0.94f; scale_y=scale_x;
        if (alpha<5) KILL;
        color_alpha=alpha-5; color_red-=5; color_green-=5;
        FINISH;
    }
    case 141: {
        unsigned char alpha=color_alpha;
        scale_x*=0.85f; scale_y=scale_x;
        if (alpha<15) KILL;
        color_alpha=alpha-15; color_red-=15; color_green-=15;
        FINISH;
    }
    case 135: {
        unsigned char alpha=color_alpha;
        scale_x+=0.3f; scale_y=scale_x;
        if (alpha<15) KILL;
        color_alpha=alpha-15;
        FINISH;
    }
    case 142: {
        unsigned char alpha=color_alpha;
        scale_x+=0.3f; scale_y=scale_x;
        if (alpha<15) KILL;
        color_alpha=alpha-15;
        FINISH;
    }
    case 150: {
        unsigned char alpha=color_alpha;
        scale_x+=0.15f; scale_y=scale_x;
        if (alpha<15) KILL;
        color_alpha=alpha-15;
        FINISH;
    }
    case 152: {
        unsigned char alpha=color_alpha;
        scale_x+=0.15f; scale_y=scale_x;
        if (alpha<15) KILL;
        color_alpha=alpha-15;
        FINISH;
    }
    case 154: {
        unsigned char alpha=color_alpha;
        scale_x+=0.15f; scale_y=scale_x;
        if (alpha<15) KILL;
        color_alpha=alpha-15;
        FINISH;
    }
    case 151: case 153: case 155:
        if (state_170==0.0) {
            if (color_alpha<240) color_alpha+=15;
            else { color_alpha=255; state_170=1.0f; }
        } else {
            if (color_alpha<15) KILL;
            color_alpha-=15;
        }
        position_y+=10.0;
        FINISH;
    case 160: {
        if (sequence_time>=25) {
            if (color_alpha<15) KILL;
            color_alpha-=15;
        }
        if (sequence_time%6==0) EMIT(161,-1);
        rotation_z+=6.0; velocity_y-=0.3f; velocity_x*=0.96f;
        if (position_y+velocity_y<=0.0 && velocity_y<0.0) velocity_y=-velocity_y;
        position_x=velocity_x*facing+position_x;
        position_y=velocity_y+position_y;
        FINISH;
    }
    case 161:
        if (color_alpha<15) KILL;
        color_alpha-=15; velocity_y-=0.005f; position_y=velocity_y+position_y;
        FINISH;
    case 162: case 163: case 164: {
        signed char decay=static_cast<signed char>(static_cast<int>(state_170));
        unsigned char alpha=color_alpha;
        if (alpha<decay) KILL;
        color_alpha=static_cast<unsigned char>(alpha-decay);
        rotation_z=state_174+rotation_z;
        velocity_y-=0.3f; velocity_x*=0.92f;
        if (position_y+velocity_y<=0.0 && velocity_y<0.0) velocity_y=-velocity_y;
        position_x=velocity_x*facing+position_x; position_y=velocity_y+position_y;
        FINISH;
    }
    case 165:
        if (color_alpha<15) KILL;
        rotation_z-=15.0; color_alpha-=15;
        scale_x+=0.3f; scale_y=scale_x;
        FINISH;
    case 200:
        if (sequence_time==0) {
            float speed=static_cast<float>(RF(10)+5.0);
            MOTION->set_components(-RF(180),speed);
        }
        rotation_z+=6.0; velocity_y-=0.5;
        if (R(100)<20) EMIT(202,1);
        if (velocity_y<0.0 && position_y<0.0) {
            if (R(100)<20) velocity_y=static_cast<float>(-velocity_y*0.5);
            sequence_time=60;
        }
        if (sequence_time>60) {
            if (color_alpha>=15) color_alpha-=15;
            else {
                if (g_weather==16) {
                    g_weather_timer+=40;
                    if (g_weather_timer>999) g_weather_timer=999;
                } else if (g_weather_timer>=41) g_weather_timer-=40;
                else g_weather_timer=1;
                dispatch_indexed_event_member(26);
                KILL;
            }
        }
        position_x=facing*velocity_x+position_x; position_y=velocity_y+position_y;
        FINISH;
    case 201:
        if (sequence_time==0) {
            float speed=static_cast<float>(RF(8)+4.0);
            MOTION->set_components(-RF(180),speed);
        }
        rotation_z-=12.0; velocity_y-=0.25;
        if (R(100)<10) EMIT(202,1);
        if (velocity_y<0.0 && position_y<0.0) {
            if (R(100)<20) velocity_y=static_cast<float>(-velocity_y*0.5);
            sequence_time=60;
        }
        if (sequence_time>60) {
            if (color_alpha>=15) color_alpha-=15;
            else {
                if (g_weather==16) {
                    g_weather_timer+=5;
                    if (g_weather_timer>999) g_weather_timer=999;
                } else if (g_weather_timer>=6) g_weather_timer-=5;
                else g_weather_timer=1;
                dispatch_indexed_event_member(26);
                KILL;
            }
        }
        position_x=facing*velocity_x+position_x; position_y=velocity_y+position_y;
        FINISH;
    case 202:
        if (sequence_time==0) MOTION->set_components(-RF(360),1.0f);
        velocity_y-=0.05f;
        if (scale_x>0.0) { scale_x-=0.01f; scale_y-=0.01f; }
        if (color_alpha>=15) {
            color_alpha-=15; color_blue-=10;
            position_x=facing*velocity_x+position_x;
            color_green-=10; position_y=velocity_y+position_y;
            FINISH;
        }
        KILL;
    case 300: advance_frame_and_dispatch(); return;
    default: return;
    }
    if (advance_frame_and_dispatch()) --state_158;
}
#undef MOTION
#undef KILL
#undef FINISH
#undef PAIRS
#undef BURST
#undef EMIT
#undef MT
#undef RF
#undef R
} // namespace th105
