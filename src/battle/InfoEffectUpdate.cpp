#include "battle/GameMode.hpp"
#include "battle/InfoEffectState.hpp"
class InfoEffectObject;
namespace th105 {
extern int g_announced_weather;
extern int g_weather_forecast;
extern int g_weather;
float __cdecl lookup_orientation_cosine_quantized_abs(float);
float __cdecl lookup_orientation_sine_quantized_abs(float);
struct InfoEffectUpdateView : InfoEffectState {
    InfoEffectObject *emit_info_effect_6609c0(int, float, float, int, int);
    void dispatch_info_state_6609f0(int);
    void update_65cb40();
    unsigned char advance_frame_and_dispatch();
    void dispatch_indexed_event_member(unsigned);
};
static inline void fade_late_info_effect(
    const short &frame, unsigned char &alpha, unsigned &state)
{
    if (frame > 150) {
        alpha -= 5;
        if (alpha == 0) --state;
    }
}

void InfoEffectUpdateView::update_65cb40()
{
    switch (current_action) {
    case 1:
        scale_x = static_cast<float>(scale_x + 0.2f);
        scale_y = static_cast<float>(scale_y + 0.2f);
        if (advance_frame_and_dispatch()) --state_158; return;
    case 2:
        if (sequence_time == 0) dispatch_indexed_event_member(47);
        if (advance_frame_and_dispatch()) --state_158; return;
    case 10: case 11: case 12: case 13:
        if (sequence_time == 0) emit_info_effect_6609c0(20,position_x,position_y,1,1);
        if (sequence_time < 15) {
            scale_x = static_cast<float>(lookup_orientation_cosine_quantized_abs(static_cast<float>(sequence_time * 6.0)) + 1.0);
            scale_y = scale_x;
        } else {
            scale_x = static_cast<float>(scale_x - 0.001f);
            scale_y = static_cast<float>(scale_y - 0.001f);
            if (sequence_time == 90) {
                emit_info_effect_6609c0(15,position_x,position_y,1,1);
                emit_info_effect_6609c0(21,position_x,position_y,1,1);
                goto retire_before_advancing;
            }
        }
        if (advance_frame_and_dispatch()) --state_158; return;
    case 15: {
        if (sequence_time == 30) dispatch_info_state_6609f0(1);
        if (scale_x <= 1.5) {
            scale_x = static_cast<float>(scale_x + 0.2f);
            scale_y = static_cast<float>(scale_y + 0.2f);
        } else {
            scale_x = static_cast<float>(scale_x + 0.001f);
            scale_y = static_cast<float>(scale_y + 0.001f);
        }
        if (sequence_time >= 30) {
            scale_x = static_cast<float>(scale_x + 0.5);
            scale_y = static_cast<float>(scale_y + 0.5);
            if (color_alpha < 15) { --state_158; return; }
            color_alpha -= 15;
        }
        if (advance_frame_and_dispatch()) --state_158; return;
    }
    case 16: {
        if (sequence_time == 0) {
            emit_info_effect_6609c0(22,position_x,position_y,1,1);
            dispatch_indexed_event_member(44);
        }
        if (scale_x <= 1.5) {
            scale_x = static_cast<float>(scale_x + 0.2f);
            scale_y = static_cast<float>(scale_y + 0.2f);
        } else {
            scale_x = static_cast<float>(scale_x + 0.001f);
            scale_y = static_cast<float>(scale_y + 0.001f);
        }
        if (sequence_time >= 60) {
            scale_x = static_cast<float>(scale_x + 0.5);
            scale_y = static_cast<float>(scale_y + 0.5);
            if (color_alpha < 15) { --state_158; return; }
            color_alpha -= 15;
        }
        if (advance_frame_and_dispatch()) --state_158; return;
    }
    case 17: {
        if (sequence_time == 0) {
            emit_info_effect_6609c0(22,position_x,position_y,1,1);
        }
        if (scale_x <= 2.0) {
            scale_x = static_cast<float>(scale_x + 0.2f);
            scale_y = static_cast<float>(scale_y + 0.2f);
        } else {
            scale_x = static_cast<float>(scale_x + 0.001f);
            scale_y = static_cast<float>(scale_y + 0.001f);
        }
        if (sequence_time >= 120) {
            scale_x = static_cast<float>(scale_x + 0.5);
            scale_y = static_cast<float>(scale_y + 0.5);
            if (color_alpha < 15) { --state_158; return; }
            color_alpha -= 15;
        }
        if (advance_frame_and_dispatch()) --state_158; return;
    }
    case 18: {
        if (sequence_time == 0) {
            emit_info_effect_6609c0(22,position_x,position_y,1,1);
        }
        if (scale_x <= 1.5) {
            scale_x = static_cast<float>(scale_x + 0.2f);
            scale_y = static_cast<float>(scale_y + 0.2f);
        } else {
            scale_x = static_cast<float>(scale_x + 0.001f);
            scale_y = static_cast<float>(scale_y + 0.001f);
        }
        if (sequence_time >= 60) {
            scale_x = static_cast<float>(scale_x + 0.5);
            scale_y = static_cast<float>(scale_y + 0.5);
            if (color_alpha < 15) { --state_158; return; }
            color_alpha -= 15;
        }
        if (advance_frame_and_dispatch()) --state_158; return;
    }
    case 20:
        scale_x = static_cast<float>(scale_x + 0.001f);
        scale_y = static_cast<float>(scale_y + 0.001f);
        if (sequence_time == 90) { --state_158; return; }
        if (advance_frame_and_dispatch()) --state_158; return;
    case 21: case 22:
        scale_x = static_cast<float>(scale_x + 0.3f);
        scale_y = static_cast<float>(scale_y + 0.3f);
        if (color_alpha < 15) { --state_158; return; }
        color_alpha -= 15;
        if (advance_frame_and_dispatch()) --state_158; return;
    case 30: case 31:
        color_alpha = static_cast<unsigned char>(127.0 - lookup_orientation_cosine_quantized_abs(static_cast<float>(sequence_time * 12.0)) * 127.0);
        ++sequence_time;
        return;
    case 32: case 33: if (advance_frame_and_dispatch()) --state_158; return;
    case 100:
        if (sequence_time == 0) {
            emit_info_effect_6609c0(103,position_x,static_cast<float>(position_y-10.0),1,1);
            if (g_announced_weather == 0 && g_weather != 16 &&
                get_game_mode() != 0) {
                emit_info_effect_6609c0(105, 320.0f, 120.0f, 1, 1);
            }
        }
        if (fade_latch_174 == 0.0) {
            if (color_alpha < 245) color_alpha += 10;
            else color_alpha = 255;
            if (sequence_time % 60 == 0) emit_info_effect_6609c0(101,position_x,position_y,1,2);
        } else {
            if (color_alpha > 10) {
                color_alpha -= 10;
            } else {
                --state_158;
                return;
            }
        }
        if (g_announced_weather != 0) fade_latch_174 = 1.0f;
        if (advance_frame_and_dispatch()) --state_158;
        return;

    // Keep this return after case 100 so VC8 shares it with the low-action fade exits.
    retire_before_advancing:
        --state_158;
        return;
    case 101: case 111: case 121: case 131: case 141: case 151: case 161: case 171: case 181: case 191: case 201: case 211: case 221: case 231: case 241: case 251: case 261:
        color_alpha = static_cast<unsigned char>(lookup_orientation_sine_quantized_abs(static_cast<float>(3 * sequence_time)) * 255.0);
        scale_x = static_cast<float>(scale_x + 0.01f);
        scale_y = scale_x;
        if (sequence_time >= 60) { --state_158; return; }
        if (advance_frame_and_dispatch()) --state_158; return;
    case 102: case 112: case 122: case 132: case 142: case 152: case 162: case 172: case 182: case 192: case 202: case 212: case 222: case 232: case 242: case 252: case 262:
            if (color_alpha <= 10) { --state_158; return; }
            color_alpha -= 10;
        if (sequence_time >= 30) sequence_time = 30;
        scale_x = static_cast<float>(lookup_orientation_sine_quantized_abs(static_cast<float>(3 * sequence_time)) * 20.0 + 1.0);
        scale_y = scale_x;
        if (advance_frame_and_dispatch()) --state_158; return;
    case 103:
        scale_x = static_cast<float>(scale_x - 0.1f);
        if (scale_x < 1.0) scale_x = 1.0f;
        scale_y = scale_x;
        if (fade_latch_174 == 0.0) {
            if (color_alpha < 245) color_alpha += 10;
            else color_alpha = 255;
        } else {
            if (color_alpha > 20) color_alpha -= 20;
            else { --state_158; return; }
        }
        if (g_announced_weather != 0) fade_latch_174 = 1.0f;
        if (advance_frame_and_dispatch()) --state_158; return;
    case 104:
        scale_x = static_cast<float>(scale_x - 0.1f);
        if (scale_x < 1.0) scale_x = 1.0f;
        scale_y = scale_x;
        if (fade_latch_174 == 0.0) {
            if (color_alpha < 245) color_alpha += 10;
            else color_alpha = 255;
        } else {
            if (color_alpha > 20) color_alpha -= 20;
            else { --state_158; return; }
        }
        if (g_weather_forecast != 0) fade_latch_174 = 1.0f;
        if (advance_frame_and_dispatch()) --state_158; return;
    case 105:
        if (fade_latch_174 == 0.0) {
            scale_x = static_cast<float>(scale_x - 0.25);
            scale_y = scale_x;
            if (scale_x <= 1.0) {
                if (color_alpha <= 240) color_alpha += 15;
                else color_alpha = 255;
                scale_x = 1.0f; scale_y = 1.0f; fade_latch_174 = 1.0f;
            }
        } else {
            fade_latch_174 = static_cast<float>(fade_latch_174 + 1.0);
            if (fade_latch_174 >= 90.0) {
                scale_y = static_cast<float>(scale_y * 0.95f);
                scale_x = static_cast<float>(scale_x + 0.1f);
            if (color_alpha <= 15) { --state_158; return; }
            color_alpha -= 15;
            }
        }
        if (g_announced_weather == 0) {
            if (color_alpha < 245) color_alpha += 10;
            else color_alpha = 255;
        } else {
            if (color_alpha > 20) color_alpha -= 20;
            else { --state_158; return; }
        }
        if (advance_frame_and_dispatch()) --state_158; return;
    case 110:
        if (sequence_time == 0) {
            emit_info_effect_6609c0(113,position_x,static_cast<float>(position_y-10.0),1,1);
            if (g_weather == 1) emit_info_effect_6609c0(115,320.0f,120.0f,1,1);
        }
        if (fade_latch_174 == 0.0) {
            if (color_alpha < 245) color_alpha += 10;
            else color_alpha = 255;
            if (sequence_time % 60 == 0) emit_info_effect_6609c0(111,position_x,position_y,1,2);
        } else {
            if (color_alpha <= 10) { --state_158; return; }
            color_alpha -= 10;
        }
        if (g_announced_weather != 1) fade_latch_174 = 1.0f;
        if (advance_frame_and_dispatch()) --state_158; return;
    case 113:
        scale_x = static_cast<float>(scale_x - 0.1f);
        if (scale_x < 1.0) scale_x = 1.0f;
        scale_y = scale_x;
        if (fade_latch_174 == 0.0) {
            if (color_alpha < 245) color_alpha += 10;
            else color_alpha = 255;
        } else {
            if (color_alpha > 20) color_alpha -= 20;
            else { --state_158; return; }
        }
        if (g_announced_weather != 1) fade_latch_174 = 1.0f;
        if (advance_frame_and_dispatch()) --state_158; return;
    case 114:
        scale_x = static_cast<float>(scale_x - 0.1f);
        if (scale_x < 1.0) scale_x = 1.0f;
        scale_y = scale_x;
        if (fade_latch_174 == 0.0) {
            if (color_alpha < 245) color_alpha += 10;
            else color_alpha = 255;
        } else {
            if (color_alpha > 20) color_alpha -= 20;
            else { --state_158; return; }
        }
        if (g_weather_forecast != 1) fade_latch_174 = 1.0f;
        if (advance_frame_and_dispatch()) --state_158; return;
    case 115:
        if (fade_latch_174 == 0.0) {
            scale_x = static_cast<float>(scale_x - 0.25);
            scale_y = scale_x;
            if (scale_x <= 1.0) {
                if (color_alpha <= 240) color_alpha += 15;
                else color_alpha = 255;
                scale_x = 1.0f; scale_y = 1.0f; fade_latch_174 = 1.0f;
            }
        } else {
            fade_latch_174 = static_cast<float>(fade_latch_174 + 1.0);
            if (fade_latch_174 >= 90.0) {
                scale_y = static_cast<float>(scale_y * 0.95f);
                scale_x = static_cast<float>(scale_x + 0.1f);
            if (color_alpha <= 15) { --state_158; return; }
            color_alpha -= 15;
            }
        }
        if (g_announced_weather == 1) {
            if (color_alpha < 245) color_alpha += 10;
            else color_alpha = 255;
        } else {
            if (color_alpha > 20) color_alpha -= 20;
            else { --state_158; return; }
        }
        if (advance_frame_and_dispatch()) --state_158; return;
    case 120:
        if (sequence_time == 0) {
            emit_info_effect_6609c0(123,position_x,static_cast<float>(position_y-10.0),1,1);
            if (g_weather == 2) emit_info_effect_6609c0(125,320.0f,120.0f,1,1);
        }
        if (fade_latch_174 == 0.0) {
            if (color_alpha < 245) color_alpha += 10;
            else color_alpha = 255;
            if (sequence_time % 60 == 0) emit_info_effect_6609c0(121,position_x,position_y,1,2);
        } else {
            if (color_alpha <= 10) { --state_158; return; }
            color_alpha -= 10;
        }
        if (g_announced_weather != 2) fade_latch_174 = 1.0f;
        if (advance_frame_and_dispatch()) --state_158; return;
    case 123:
        scale_x = static_cast<float>(scale_x - 0.1f);
        if (scale_x < 1.0) scale_x = 1.0f;
        scale_y = scale_x;
        if (fade_latch_174 == 0.0) {
            if (color_alpha < 245) color_alpha += 10;
            else color_alpha = 255;
        } else {
            if (color_alpha > 20) color_alpha -= 20;
            else { --state_158; return; }
        }
        if (g_announced_weather != 2) fade_latch_174 = 1.0f;
        if (advance_frame_and_dispatch()) --state_158; return;
    case 124:
        scale_x = static_cast<float>(scale_x - 0.1f);
        if (scale_x < 1.0) scale_x = 1.0f;
        scale_y = scale_x;
        if (fade_latch_174 == 0.0) {
            if (color_alpha < 245) color_alpha += 10;
            else color_alpha = 255;
        } else {
            if (color_alpha > 20) color_alpha -= 20;
            else { --state_158; return; }
        }
        if (g_weather_forecast != 2) fade_latch_174 = 1.0f;
        if (advance_frame_and_dispatch()) --state_158; return;
    case 125:
        if (fade_latch_174 == 0.0) {
            scale_x = static_cast<float>(scale_x - 0.25);
            scale_y = scale_x;
            if (scale_x <= 1.0) {
                if (color_alpha <= 240) color_alpha += 15;
                else color_alpha = 255;
                scale_x = 1.0f; scale_y = 1.0f; fade_latch_174 = 1.0f;
            }
        } else {
            fade_latch_174 = static_cast<float>(fade_latch_174 + 1.0);
            if (fade_latch_174 >= 90.0) {
                scale_y = static_cast<float>(scale_y * 0.95f);
                scale_x = static_cast<float>(scale_x + 0.1f);
            if (color_alpha <= 15) { --state_158; return; }
            color_alpha -= 15;
            }
        }
        if (g_announced_weather == 2) {
            if (color_alpha < 245) color_alpha += 10;
            else color_alpha = 255;
        } else {
            if (color_alpha > 20) color_alpha -= 20;
            else { --state_158; return; }
        }
        if (advance_frame_and_dispatch()) --state_158; return;
    case 130:
        if (sequence_time == 0) {
            emit_info_effect_6609c0(133,position_x,static_cast<float>(position_y-10.0),1,1);
            if (g_weather == 3) emit_info_effect_6609c0(135,320.0f,120.0f,1,1);
        }
        if (fade_latch_174 == 0.0) {
            if (color_alpha < 245) color_alpha += 10;
            else color_alpha = 255;
            if (sequence_time % 60 == 0) emit_info_effect_6609c0(131,position_x,position_y,1,2);
        } else {
            if (color_alpha <= 10) { --state_158; return; }
            color_alpha -= 10;
        }
        if (g_announced_weather != 3) fade_latch_174 = 1.0f;
        if (advance_frame_and_dispatch()) --state_158; return;
    case 133:
        scale_x = static_cast<float>(scale_x - 0.1f);
        if (scale_x < 1.0) scale_x = 1.0f;
        scale_y = scale_x;
        if (fade_latch_174 == 0.0) {
            if (color_alpha < 245) color_alpha += 10;
            else color_alpha = 255;
        } else {
            if (color_alpha > 20) color_alpha -= 20;
            else { --state_158; return; }
        }
        if (g_announced_weather != 3) fade_latch_174 = 1.0f;
        if (advance_frame_and_dispatch()) --state_158; return;
    case 134:
        scale_x = static_cast<float>(scale_x - 0.1f);
        if (scale_x < 1.0) scale_x = 1.0f;
        scale_y = scale_x;
        if (fade_latch_174 == 0.0) {
            if (color_alpha < 245) color_alpha += 10;
            else color_alpha = 255;
        } else {
            if (color_alpha > 20) color_alpha -= 20;
            else { --state_158; return; }
        }
        if (g_weather_forecast != 3) fade_latch_174 = 1.0f;
        if (advance_frame_and_dispatch()) --state_158; return;
    case 135:
        if (fade_latch_174 == 0.0) {
            scale_x = static_cast<float>(scale_x - 0.25);
            scale_y = scale_x;
            if (scale_x <= 1.0) {
                if (color_alpha <= 240) color_alpha += 15;
                else color_alpha = 255;
                scale_x = 1.0f; scale_y = 1.0f; fade_latch_174 = 1.0f;
            }
        } else {
            fade_latch_174 = static_cast<float>(fade_latch_174 + 1.0);
            if (fade_latch_174 >= 90.0) {
                scale_y = static_cast<float>(scale_y * 0.95f);
                scale_x = static_cast<float>(scale_x + 0.1f);
            if (color_alpha <= 15) { --state_158; return; }
            color_alpha -= 15;
            }
        }
        if (g_announced_weather == 3) {
            if (color_alpha < 245) color_alpha += 10;
            else color_alpha = 255;
        } else {
            if (color_alpha > 20) color_alpha -= 20;
            else { --state_158; return; }
        }
        if (advance_frame_and_dispatch()) --state_158; return;
    case 140:
        if (sequence_time == 0) {
            emit_info_effect_6609c0(143,position_x,static_cast<float>(position_y-10.0),1,1);
            if (g_weather == 4) emit_info_effect_6609c0(145,320.0f,120.0f,1,1);
        }
        if (fade_latch_174 == 0.0) {
            if (color_alpha < 245) color_alpha += 10;
            else color_alpha = 255;
            if (sequence_time % 60 == 0) emit_info_effect_6609c0(141,position_x,position_y,1,2);
        } else {
            if (color_alpha <= 10) { --state_158; return; }
            color_alpha -= 10;
        }
        if (g_announced_weather != 4) fade_latch_174 = 1.0f;
        if (advance_frame_and_dispatch()) --state_158; return;
    case 143:
        scale_x = static_cast<float>(scale_x - 0.1f);
        if (scale_x < 1.0) scale_x = 1.0f;
        scale_y = scale_x;
        if (fade_latch_174 == 0.0) {
            if (color_alpha < 245) color_alpha += 10;
            else color_alpha = 255;
        } else {
            if (color_alpha > 20) color_alpha -= 20;
            else { --state_158; return; }
        }
        if (g_announced_weather != 4) fade_latch_174 = 1.0f;
        if (advance_frame_and_dispatch()) --state_158; return;
    case 144:
        scale_x = static_cast<float>(scale_x - 0.1f);
        if (scale_x < 1.0) scale_x = 1.0f;
        scale_y = scale_x;
        if (fade_latch_174 == 0.0) {
            if (color_alpha < 245) color_alpha += 10;
            else color_alpha = 255;
        } else {
            if (color_alpha > 20) color_alpha -= 20;
            else { --state_158; return; }
        }
        if (g_weather_forecast != 4) fade_latch_174 = 1.0f;
        if (advance_frame_and_dispatch()) --state_158; return;
    case 145:
        if (fade_latch_174 == 0.0) {
            scale_x = static_cast<float>(scale_x - 0.25);
            scale_y = scale_x;
            if (scale_x <= 1.0) {
                if (color_alpha <= 240) color_alpha += 15;
                else color_alpha = 255;
                scale_x = 1.0f; scale_y = 1.0f; fade_latch_174 = 1.0f;
            }
        } else {
            fade_latch_174 = static_cast<float>(fade_latch_174 + 1.0);
            if (fade_latch_174 >= 90.0) {
                scale_y = static_cast<float>(scale_y * 0.95f);
                scale_x = static_cast<float>(scale_x + 0.1f);
            if (color_alpha <= 15) { --state_158; return; }
            color_alpha -= 15;
            }
        }
        if (g_announced_weather == 4) {
            if (color_alpha < 245) color_alpha += 10;
            else color_alpha = 255;
        } else {
            if (color_alpha > 20) color_alpha -= 20;
            else { --state_158; return; }
        }
        if (advance_frame_and_dispatch()) --state_158; return;
    case 150:
        if (sequence_time == 0) {
            emit_info_effect_6609c0(153,position_x,static_cast<float>(position_y-10.0),1,1);
            if (g_weather == 5) emit_info_effect_6609c0(155,320.0f,120.0f,1,1);
        }
        if (fade_latch_174 == 0.0) {
            if (color_alpha < 245) color_alpha += 10;
            else color_alpha = 255;
            if (sequence_time % 60 == 0) emit_info_effect_6609c0(151,position_x,position_y,1,2);
        } else {
            if (color_alpha <= 10) { --state_158; return; }
            color_alpha -= 10;
        }
        if (g_announced_weather != 5) fade_latch_174 = 1.0f;
        if (advance_frame_and_dispatch()) --state_158; return;
    case 153:
        scale_x = static_cast<float>(scale_x - 0.1f);
        if (scale_x < 1.0) scale_x = 1.0f;
        scale_y = scale_x;
        if (fade_latch_174 == 0.0) {
            if (color_alpha < 245) color_alpha += 10;
            else color_alpha = 255;
        } else {
            if (color_alpha > 20) color_alpha -= 20;
            else { --state_158; return; }
        }
        if (g_announced_weather != 5) fade_latch_174 = 1.0f;
        if (advance_frame_and_dispatch()) --state_158; return;
    case 154:
        scale_x = static_cast<float>(scale_x - 0.1f);
        if (scale_x < 1.0) scale_x = 1.0f;
        scale_y = scale_x;
        if (fade_latch_174 == 0.0) {
            if (color_alpha < 245) color_alpha += 10;
            else color_alpha = 255;
        } else {
            if (color_alpha > 20) color_alpha -= 20;
            else { --state_158; return; }
        }
        if (g_weather_forecast != 5) fade_latch_174 = 1.0f;
        if (advance_frame_and_dispatch()) --state_158; return;
    case 155:
        if (fade_latch_174 == 0.0) {
            scale_x = static_cast<float>(scale_x - 0.25);
            scale_y = scale_x;
            if (scale_x <= 1.0) {
                if (color_alpha <= 240) color_alpha += 15;
                else color_alpha = 255;
                scale_x = 1.0f; scale_y = 1.0f; fade_latch_174 = 1.0f;
            }
        } else {
            fade_latch_174 = static_cast<float>(fade_latch_174 + 1.0);
            if (fade_latch_174 >= 90.0) {
                scale_y = static_cast<float>(scale_y * 0.95f);
                scale_x = static_cast<float>(scale_x + 0.1f);
            if (color_alpha <= 15) { --state_158; return; }
            color_alpha -= 15;
            }
        }
        if (g_announced_weather == 5) {
            if (color_alpha < 245) color_alpha += 10;
            else color_alpha = 255;
        } else {
            if (color_alpha > 20) color_alpha -= 20;
            else { --state_158; return; }
        }
        if (advance_frame_and_dispatch()) --state_158; return;
    case 160:
        if (sequence_time == 0) {
            emit_info_effect_6609c0(163,position_x,static_cast<float>(position_y-10.0),1,1);
            if (g_weather == 6) emit_info_effect_6609c0(165,320.0f,120.0f,1,1);
        }
        if (fade_latch_174 == 0.0) {
            if (color_alpha < 245) color_alpha += 10;
            else color_alpha = 255;
            if (sequence_time % 60 == 0) emit_info_effect_6609c0(161,position_x,position_y,1,2);
        } else {
            if (color_alpha <= 10) { --state_158; return; }
            color_alpha -= 10;
        }
        if (g_announced_weather != 6) fade_latch_174 = 1.0f;
        if (advance_frame_and_dispatch()) --state_158; return;
    case 163:
        scale_x = static_cast<float>(scale_x - 0.1f);
        if (scale_x < 1.0) scale_x = 1.0f;
        scale_y = scale_x;
        if (fade_latch_174 == 0.0) {
            if (color_alpha < 245) color_alpha += 10;
            else color_alpha = 255;
        } else {
            if (color_alpha > 20) color_alpha -= 20;
            else { --state_158; return; }
        }
        if (g_announced_weather != 6) fade_latch_174 = 1.0f;
        if (advance_frame_and_dispatch()) --state_158; return;
    case 164:
        scale_x = static_cast<float>(scale_x - 0.1f);
        if (scale_x < 1.0) scale_x = 1.0f;
        scale_y = scale_x;
        if (fade_latch_174 == 0.0) {
            if (color_alpha < 245) color_alpha += 10;
            else color_alpha = 255;
        } else {
            if (color_alpha > 20) color_alpha -= 20;
            else { --state_158; return; }
        }
        if (g_weather_forecast != 6) fade_latch_174 = 1.0f;
        if (advance_frame_and_dispatch()) --state_158; return;
    case 165:
        if (fade_latch_174 == 0.0) {
            scale_x = static_cast<float>(scale_x - 0.25);
            scale_y = scale_x;
            if (scale_x <= 1.0) {
                if (color_alpha <= 240) color_alpha += 15;
                else color_alpha = 255;
                scale_x = 1.0f; scale_y = 1.0f; fade_latch_174 = 1.0f;
            }
        } else {
            fade_latch_174 = static_cast<float>(fade_latch_174 + 1.0);
            if (fade_latch_174 >= 90.0) {
                scale_y = static_cast<float>(scale_y * 0.95f);
                scale_x = static_cast<float>(scale_x + 0.1f);
            if (color_alpha <= 15) { --state_158; return; }
            color_alpha -= 15;
            }
        }
        if (g_announced_weather == 6) {
            if (color_alpha < 245) color_alpha += 10;
            else color_alpha = 255;
        } else {
            if (color_alpha > 20) color_alpha -= 20;
            else { --state_158; return; }
        }
        if (advance_frame_and_dispatch()) --state_158; return;
    case 170:
        if (sequence_time == 0) {
            emit_info_effect_6609c0(173,position_x,static_cast<float>(position_y-10.0),1,1);
            if (g_weather == 7) emit_info_effect_6609c0(175,320.0f,120.0f,1,1);
        }
        if (fade_latch_174 == 0.0) {
            if (color_alpha < 245) color_alpha += 10;
            else color_alpha = 255;
            if (sequence_time % 60 == 0) emit_info_effect_6609c0(171,position_x,position_y,1,2);
        } else {
            if (color_alpha <= 10) { --state_158; return; }
            color_alpha -= 10;
        }
        if (g_announced_weather != 7) fade_latch_174 = 1.0f;
        if (advance_frame_and_dispatch()) --state_158; return;
    case 173:
        scale_x = static_cast<float>(scale_x - 0.1f);
        if (scale_x < 1.0) scale_x = 1.0f;
        scale_y = scale_x;
        if (fade_latch_174 == 0.0) {
            if (color_alpha < 245) color_alpha += 10;
            else color_alpha = 255;
        } else {
            if (color_alpha > 20) color_alpha -= 20;
            else { --state_158; return; }
        }
        if (g_announced_weather != 7) fade_latch_174 = 1.0f;
        if (advance_frame_and_dispatch()) --state_158; return;
    case 174:
        scale_x = static_cast<float>(scale_x - 0.1f);
        if (scale_x < 1.0) scale_x = 1.0f;
        scale_y = scale_x;
        if (fade_latch_174 == 0.0) {
            if (color_alpha < 245) color_alpha += 10;
            else color_alpha = 255;
        } else {
            if (color_alpha > 20) color_alpha -= 20;
            else { --state_158; return; }
        }
        if (g_weather_forecast != 7) fade_latch_174 = 1.0f;
        if (advance_frame_and_dispatch()) --state_158; return;
    case 175:
        if (fade_latch_174 == 0.0) {
            scale_x = static_cast<float>(scale_x - 0.25);
            scale_y = scale_x;
            if (scale_x <= 1.0) {
                if (color_alpha <= 240) color_alpha += 15;
                else color_alpha = 255;
                scale_x = 1.0f; scale_y = 1.0f; fade_latch_174 = 1.0f;
            }
        } else {
            fade_latch_174 = static_cast<float>(fade_latch_174 + 1.0);
            if (fade_latch_174 >= 90.0) {
                scale_y = static_cast<float>(scale_y * 0.95f);
                scale_x = static_cast<float>(scale_x + 0.1f);
            if (color_alpha <= 15) { --state_158; return; }
            color_alpha -= 15;
            }
        }
        if (g_announced_weather == 7) {
            if (color_alpha < 245) color_alpha += 10;
            else color_alpha = 255;
        } else {
            if (color_alpha > 20) color_alpha -= 20;
            else { --state_158; return; }
        }
        if (advance_frame_and_dispatch()) --state_158; return;
    case 180:
        if (sequence_time == 0) {
            emit_info_effect_6609c0(183,position_x,static_cast<float>(position_y-10.0),1,1);
            if (g_weather == 8) emit_info_effect_6609c0(185,320.0f,120.0f,1,1);
        }
        if (fade_latch_174 == 0.0) {
            if (color_alpha < 245) color_alpha += 10;
            else color_alpha = 255;
            if (sequence_time % 60 == 0) emit_info_effect_6609c0(181,position_x,position_y,1,2);
        } else {
            if (color_alpha <= 10) { --state_158; return; }
            color_alpha -= 10;
        }
        if (g_announced_weather != 8) fade_latch_174 = 1.0f;
        if (advance_frame_and_dispatch()) --state_158; return;
    case 183:
        scale_x = static_cast<float>(scale_x - 0.1f);
        if (scale_x < 1.0) scale_x = 1.0f;
        scale_y = scale_x;
        if (fade_latch_174 == 0.0) {
            if (color_alpha < 245) color_alpha += 10;
            else color_alpha = 255;
        } else {
            if (color_alpha > 20) color_alpha -= 20;
            else { --state_158; return; }
        }
        if (g_announced_weather != 8) fade_latch_174 = 1.0f;
        if (advance_frame_and_dispatch()) --state_158; return;
    case 184:
        scale_x = static_cast<float>(scale_x - 0.1f);
        if (scale_x < 1.0) scale_x = 1.0f;
        scale_y = scale_x;
        if (fade_latch_174 == 0.0) {
            if (color_alpha < 245) color_alpha += 10;
            else color_alpha = 255;
        } else {
            if (color_alpha > 20) color_alpha -= 20;
            else { --state_158; return; }
        }
        if (g_weather_forecast != 8) fade_latch_174 = 1.0f;
        if (advance_frame_and_dispatch()) --state_158; return;
    case 185:
        if (fade_latch_174 == 0.0) {
            scale_x = static_cast<float>(scale_x - 0.25);
            scale_y = scale_x;
            if (scale_x <= 1.0) {
                if (color_alpha <= 240) color_alpha += 15;
                else color_alpha = 255;
                scale_x = 1.0f; scale_y = 1.0f; fade_latch_174 = 1.0f;
            }
        } else {
            fade_latch_174 = static_cast<float>(fade_latch_174 + 1.0);
            if (fade_latch_174 >= 90.0) {
                scale_y = static_cast<float>(scale_y * 0.95f);
                scale_x = static_cast<float>(scale_x + 0.1f);
            if (color_alpha <= 15) { --state_158; return; }
            color_alpha -= 15;
            }
        }
        if (g_announced_weather == 8) {
            if (color_alpha < 245) color_alpha += 10;
            else color_alpha = 255;
        } else {
            if (color_alpha > 20) color_alpha -= 20;
            else { --state_158; return; }
        }
        if (advance_frame_and_dispatch()) --state_158; return;
    case 190:
        if (sequence_time == 0) {
            emit_info_effect_6609c0(193,position_x,static_cast<float>(position_y-10.0),1,1);
            if (g_weather == 9) emit_info_effect_6609c0(195,320.0f,120.0f,1,1);
        }
        if (fade_latch_174 == 0.0) {
            if (color_alpha < 245) color_alpha += 10;
            else color_alpha = 255;
            if (sequence_time % 60 == 0) emit_info_effect_6609c0(191,position_x,position_y,1,2);
        } else {
            if (color_alpha <= 10) { --state_158; return; }
            color_alpha -= 10;
        }
        if (g_announced_weather != 9) fade_latch_174 = 1.0f;
        if (advance_frame_and_dispatch()) --state_158; return;
    case 193:
        scale_x = static_cast<float>(scale_x - 0.1f);
        if (scale_x < 1.0) scale_x = 1.0f;
        scale_y = scale_x;
        if (fade_latch_174 == 0.0) {
            if (color_alpha < 245) color_alpha += 10;
            else color_alpha = 255;
        } else {
            if (color_alpha > 20) color_alpha -= 20;
            else { --state_158; return; }
        }
        if (g_announced_weather != 9) fade_latch_174 = 1.0f;
        if (advance_frame_and_dispatch()) --state_158; return;
    case 194:
        scale_x = static_cast<float>(scale_x - 0.1f);
        if (scale_x < 1.0) scale_x = 1.0f;
        scale_y = scale_x;
        if (fade_latch_174 == 0.0) {
            if (color_alpha < 245) color_alpha += 10;
            else color_alpha = 255;
        } else {
            if (color_alpha > 20) color_alpha -= 20;
            else { --state_158; return; }
        }
        if (g_weather_forecast != 9) fade_latch_174 = 1.0f;
        if (advance_frame_and_dispatch()) --state_158; return;
    case 195:
        if (fade_latch_174 == 0.0) {
            scale_x = static_cast<float>(scale_x - 0.25);
            scale_y = scale_x;
            if (scale_x <= 1.0) {
                if (color_alpha <= 240) color_alpha += 15;
                else color_alpha = 255;
                scale_x = 1.0f; scale_y = 1.0f; fade_latch_174 = 1.0f;
            }
        } else {
            fade_latch_174 = static_cast<float>(fade_latch_174 + 1.0);
            if (fade_latch_174 >= 90.0) {
                scale_y = static_cast<float>(scale_y * 0.95f);
                scale_x = static_cast<float>(scale_x + 0.1f);
            if (color_alpha <= 15) { --state_158; return; }
            color_alpha -= 15;
            }
        }
        if (g_announced_weather == 9) {
            if (color_alpha < 245) color_alpha += 10;
            else color_alpha = 255;
        } else {
            if (color_alpha > 20) color_alpha -= 20;
            else { --state_158; return; }
        }
        if (advance_frame_and_dispatch()) --state_158; return;
    case 200:
        if (sequence_time == 0) {
            emit_info_effect_6609c0(203,position_x,static_cast<float>(position_y-10.0),1,1);
            if (g_weather == 17) emit_info_effect_6609c0(205,320.0f,120.0f,1,1);
        }
        if (fade_latch_174 == 0.0) {
            if (color_alpha < 245) color_alpha += 10;
            else color_alpha = 255;
            if (sequence_time % 60 == 0) emit_info_effect_6609c0(201,position_x,position_y,1,2);
        } else {
            if (color_alpha <= 10) { --state_158; return; }
            color_alpha -= 10;
        }
        if (g_announced_weather != 17) fade_latch_174 = 1.0f;
        if (advance_frame_and_dispatch()) --state_158; return;
    case 203:
        scale_x = static_cast<float>(scale_x - 0.1f);
        if (scale_x < 1.0) scale_x = 1.0f;
        scale_y = scale_x;
        if (fade_latch_174 == 0.0) {
            if (color_alpha < 245) color_alpha += 10;
            else color_alpha = 255;
        } else {
            if (color_alpha > 20) color_alpha -= 20;
            else { --state_158; return; }
        }
        if (g_announced_weather != 17) fade_latch_174 = 1.0f;
        if (advance_frame_and_dispatch()) --state_158; return;
    case 204:
        scale_x = static_cast<float>(scale_x - 0.1f);
        if (scale_x < 1.0) scale_x = 1.0f;
        scale_y = scale_x;
        if (fade_latch_174 == 0.0) {
            if (color_alpha < 245) color_alpha += 10;
            else color_alpha = 255;
        } else {
            if (color_alpha > 20) color_alpha -= 20;
            else { --state_158; return; }
        }
        if (g_weather_forecast != 17) fade_latch_174 = 1.0f;
        if (advance_frame_and_dispatch()) --state_158; return;
    case 205:
        if (fade_latch_174 == 0.0) {
            scale_x = static_cast<float>(scale_x - 0.25);
            scale_y = scale_x;
            if (scale_x <= 1.0) {
                if (color_alpha <= 240) color_alpha += 15;
                else color_alpha = 255;
                scale_x = 1.0f; scale_y = 1.0f; fade_latch_174 = 1.0f;
            }
        } else {
            fade_latch_174 = static_cast<float>(fade_latch_174 + 1.0);
            if (fade_latch_174 >= 90.0) {
                scale_y = static_cast<float>(scale_y * 0.95f);
                scale_x = static_cast<float>(scale_x + 0.1f);
            if (color_alpha <= 15) { --state_158; return; }
            color_alpha -= 15;
            }
        }
        if (g_announced_weather == 17) {
            if (color_alpha < 245) color_alpha += 10;
            else color_alpha = 255;
        } else {
            if (color_alpha > 20) color_alpha -= 20;
            else { --state_158; return; }
        }
        if (advance_frame_and_dispatch()) --state_158; return;
    case 210:
        if (sequence_time == 0) {
            emit_info_effect_6609c0(213,position_x,static_cast<float>(position_y-10.0),1,1);
            if (g_announced_weather == 10 && g_weather != 16 && get_game_mode() != 0) emit_info_effect_6609c0(215,320.0f,120.0f,1,1);
        }
        if (fade_latch_174 == 0.0) {
            if (color_alpha < 245) color_alpha += 10;
            else color_alpha = 255;
            if (sequence_time % 60 == 0) emit_info_effect_6609c0(211,position_x,position_y,1,2);
        } else {
            if (color_alpha <= 10) { --state_158; return; }
            color_alpha -= 10;
        }
        if (g_announced_weather != 10) fade_latch_174 = 1.0f;
        if (advance_frame_and_dispatch()) --state_158; return;
    case 213:
        scale_x = static_cast<float>(scale_x - 0.1f);
        if (scale_x < 1.0) scale_x = 1.0f;
        scale_y = scale_x;
        if (fade_latch_174 == 0.0) {
            if (color_alpha < 245) color_alpha += 10;
            else color_alpha = 255;
        } else {
            if (color_alpha > 20) color_alpha -= 20;
            else { --state_158; return; }
        }
        if (g_announced_weather != 10) fade_latch_174 = 1.0f;
        if (advance_frame_and_dispatch()) --state_158; return;
    case 214:
        scale_x = static_cast<float>(scale_x - 0.1f);
        if (scale_x < 1.0) scale_x = 1.0f;
        scale_y = scale_x;
        if (fade_latch_174 == 0.0) {
            if (color_alpha < 245) color_alpha += 10;
            else color_alpha = 255;
        } else {
            if (color_alpha > 20) color_alpha -= 20;
            else { --state_158; return; }
        }
        if (g_weather_forecast != 10) fade_latch_174 = 1.0f;
        if (advance_frame_and_dispatch()) --state_158; return;
    case 215:
        if (fade_latch_174 == 0.0) {
            scale_x = static_cast<float>(scale_x - 0.25);
            scale_y = scale_x;
            if (scale_x <= 1.0) {
                if (color_alpha <= 240) color_alpha += 15;
                else color_alpha = 255;
                scale_x = 1.0f; scale_y = 1.0f; fade_latch_174 = 1.0f;
            }
        } else {
            fade_latch_174 = static_cast<float>(fade_latch_174 + 1.0);
            if (fade_latch_174 >= 90.0) {
                scale_y = static_cast<float>(scale_y * 0.95f);
                scale_x = static_cast<float>(scale_x + 0.1f);
            if (color_alpha <= 15) { --state_158; return; }
            color_alpha -= 15;
            }
        }
        if (g_announced_weather == 10) {
            if (color_alpha < 245) color_alpha += 10;
            else color_alpha = 255;
        } else {
            if (color_alpha > 20) color_alpha -= 20;
            else { --state_158; return; }
        }
        if (advance_frame_and_dispatch()) --state_158; return;
    case 220:
        if (sequence_time == 0) {
            emit_info_effect_6609c0(223,position_x,static_cast<float>(position_y-10.0),1,1);
            if (g_weather == 11) emit_info_effect_6609c0(225,320.0f,120.0f,1,1);
        }
        if (fade_latch_174 == 0.0) {
            if (color_alpha < 245) color_alpha += 10;
            else color_alpha = 255;
            if (sequence_time % 60 == 0) emit_info_effect_6609c0(221,position_x,position_y,1,2);
        } else {
            if (color_alpha <= 10) { --state_158; return; }
            color_alpha -= 10;
        }
        if (g_announced_weather != 11) fade_latch_174 = 1.0f;
        if (advance_frame_and_dispatch()) --state_158; return;
    case 223:
        scale_x = static_cast<float>(scale_x - 0.1f);
        if (scale_x < 1.0) scale_x = 1.0f;
        scale_y = scale_x;
        if (fade_latch_174 == 0.0) {
            if (color_alpha < 245) color_alpha += 10;
            else color_alpha = 255;
        } else {
            if (color_alpha > 20) color_alpha -= 20;
            else { --state_158; return; }
        }
        if (g_announced_weather != 11) fade_latch_174 = 1.0f;
        if (advance_frame_and_dispatch()) --state_158; return;
    case 224:
        scale_x = static_cast<float>(scale_x - 0.1f);
        if (scale_x < 1.0) scale_x = 1.0f;
        scale_y = scale_x;
        if (fade_latch_174 == 0.0) {
            if (color_alpha < 245) color_alpha += 10;
            else color_alpha = 255;
        } else {
            if (color_alpha > 20) color_alpha -= 20;
            else { --state_158; return; }
        }
        if (g_weather_forecast != 11) fade_latch_174 = 1.0f;
        if (advance_frame_and_dispatch()) --state_158; return;
    case 225:
        if (fade_latch_174 == 0.0) {
            scale_x = static_cast<float>(scale_x - 0.25);
            scale_y = scale_x;
            if (scale_x <= 1.0) {
                if (color_alpha <= 240) color_alpha += 15;
                else color_alpha = 255;
                scale_x = 1.0f; scale_y = 1.0f; fade_latch_174 = 1.0f;
            }
        } else {
            fade_latch_174 = static_cast<float>(fade_latch_174 + 1.0);
            if (fade_latch_174 >= 90.0) {
                scale_y = static_cast<float>(scale_y * 0.95f);
                scale_x = static_cast<float>(scale_x + 0.1f);
            if (color_alpha <= 15) { --state_158; return; }
            color_alpha -= 15;
            }
        }
        if (g_announced_weather == 11) {
            if (color_alpha < 245) color_alpha += 10;
            else color_alpha = 255;
        } else {
            if (color_alpha > 20) color_alpha -= 20;
            else { --state_158; return; }
        }
        if (advance_frame_and_dispatch()) --state_158; return;
    case 230:
        if (sequence_time == 0) {
            emit_info_effect_6609c0(233,position_x,static_cast<float>(position_y-10.0),1,1);
            if (g_weather == 12) emit_info_effect_6609c0(235,320.0f,120.0f,1,1);
        }
        if (fade_latch_174 == 0.0) {
            if (color_alpha < 245) color_alpha += 10;
            else color_alpha = 255;
            if (sequence_time % 60 == 0) emit_info_effect_6609c0(231,position_x,position_y,1,2);
        } else {
            if (color_alpha <= 10) { --state_158; return; }
            color_alpha -= 10;
        }
        if (g_announced_weather != 12) fade_latch_174 = 1.0f;
        if (advance_frame_and_dispatch()) --state_158; return;
    case 233:
        scale_x = static_cast<float>(scale_x - 0.1f);
        if (scale_x < 1.0) scale_x = 1.0f;
        scale_y = scale_x;
        if (fade_latch_174 == 0.0) {
            if (color_alpha < 245) color_alpha += 10;
            else color_alpha = 255;
        } else {
            if (color_alpha > 20) color_alpha -= 20;
            else { --state_158; return; }
        }
        if (g_announced_weather != 12) fade_latch_174 = 1.0f;
        if (advance_frame_and_dispatch()) --state_158; return;
    case 234:
        scale_x = static_cast<float>(scale_x - 0.1f);
        if (scale_x < 1.0) scale_x = 1.0f;
        scale_y = scale_x;
        if (fade_latch_174 == 0.0) {
            if (color_alpha < 245) color_alpha += 10;
            else color_alpha = 255;
        } else {
            if (color_alpha > 20) color_alpha -= 20;
            else { --state_158; return; }
        }
        if (g_weather_forecast != 12) fade_latch_174 = 1.0f;
        if (advance_frame_and_dispatch()) --state_158; return;
    case 235:
        if (fade_latch_174 == 0.0) {
            scale_x = static_cast<float>(scale_x - 0.25);
            scale_y = scale_x;
            if (scale_x <= 1.0) {
                if (color_alpha <= 240) color_alpha += 15;
                else color_alpha = 255;
                scale_x = 1.0f; scale_y = 1.0f; fade_latch_174 = 1.0f;
            }
        } else {
            fade_latch_174 = static_cast<float>(fade_latch_174 + 1.0);
            if (fade_latch_174 >= 90.0) {
                scale_y = static_cast<float>(scale_y * 0.95f);
                scale_x = static_cast<float>(scale_x + 0.1f);
            if (color_alpha <= 15) { --state_158; return; }
            color_alpha -= 15;
            }
        }
        if (g_announced_weather == 12) {
            if (color_alpha < 245) color_alpha += 10;
            else color_alpha = 255;
        } else {
            if (color_alpha > 20) color_alpha -= 20;
            else { --state_158; return; }
        }
        if (advance_frame_and_dispatch()) --state_158; return;
    case 240:
        if (sequence_time == 0) {
            emit_info_effect_6609c0(243,position_x,static_cast<float>(position_y-10.0),1,1);
            if (g_weather == 13) emit_info_effect_6609c0(245,320.0f,120.0f,1,1);
        }
        if (fade_latch_174 == 0.0) {
            if (color_alpha < 245) color_alpha += 10;
            else color_alpha = 255;
            if (sequence_time % 60 == 0) emit_info_effect_6609c0(241,position_x,position_y,1,2);
        } else {
            if (color_alpha <= 10) { --state_158; return; }
            color_alpha -= 10;
        }
        if (g_announced_weather != 13) fade_latch_174 = 1.0f;
        if (advance_frame_and_dispatch()) --state_158; return;
    case 243:
        scale_x = static_cast<float>(scale_x - 0.1f);
        if (scale_x < 1.0) scale_x = 1.0f;
        scale_y = scale_x;
        if (fade_latch_174 == 0.0) {
            if (color_alpha < 245) color_alpha += 10;
            else color_alpha = 255;
        } else {
            if (color_alpha > 20) color_alpha -= 20;
            else { --state_158; return; }
        }
        if (g_announced_weather != 13) fade_latch_174 = 1.0f;
        if (advance_frame_and_dispatch()) --state_158; return;
    case 244:
        scale_x = static_cast<float>(scale_x - 0.1f);
        if (scale_x < 1.0) scale_x = 1.0f;
        scale_y = scale_x;
        if (fade_latch_174 == 0.0) {
            if (color_alpha < 245) color_alpha += 10;
            else color_alpha = 255;
        } else {
            if (color_alpha > 20) color_alpha -= 20;
            else { --state_158; return; }
        }
        if (g_weather_forecast != 13) fade_latch_174 = 1.0f;
        if (advance_frame_and_dispatch()) --state_158; return;
    case 245:
        if (fade_latch_174 == 0.0) {
            scale_x = static_cast<float>(scale_x - 0.25);
            scale_y = scale_x;
            if (scale_x <= 1.0) {
                if (color_alpha <= 240) color_alpha += 15;
                else color_alpha = 255;
                scale_x = 1.0f; scale_y = 1.0f; fade_latch_174 = 1.0f;
            }
        } else {
            fade_latch_174 = static_cast<float>(fade_latch_174 + 1.0);
            if (fade_latch_174 >= 90.0) {
                scale_y = static_cast<float>(scale_y * 0.95f);
                scale_x = static_cast<float>(scale_x + 0.1f);
            if (color_alpha <= 15) { --state_158; return; }
            color_alpha -= 15;
            }
        }
        if (g_announced_weather == 13) {
            if (color_alpha < 245) color_alpha += 10;
            else color_alpha = 255;
        } else {
            if (color_alpha > 20) color_alpha -= 20;
            else { --state_158; return; }
        }
        if (advance_frame_and_dispatch()) --state_158; return;
    case 250:
        if (sequence_time == 0) {
            emit_info_effect_6609c0(253,position_x,static_cast<float>(position_y-10.0),1,1);
            if (g_announced_weather == 14 && g_weather != 16 && get_game_mode() != 0) emit_info_effect_6609c0(255,320.0f,120.0f,1,1);
        }
        if (fade_latch_174 == 0.0) {
            if (color_alpha < 245) color_alpha += 10;
            else color_alpha = 255;
            if (sequence_time % 60 == 0) emit_info_effect_6609c0(251,position_x,position_y,1,2);
        } else {
            if (color_alpha <= 10) { --state_158; return; }
            color_alpha -= 10;
        }
        if (g_announced_weather != 14) fade_latch_174 = 1.0f;
        if (advance_frame_and_dispatch()) --state_158; return;
    case 253:
        scale_x = static_cast<float>(scale_x - 0.1f);
        if (scale_x < 1.0) scale_x = 1.0f;
        scale_y = scale_x;
        if (fade_latch_174 == 0.0) {
            if (color_alpha < 245) color_alpha += 10;
            else color_alpha = 255;
        } else {
            if (color_alpha > 20) color_alpha -= 20;
            else { --state_158; return; }
        }
        if (g_announced_weather != 14) fade_latch_174 = 1.0f;
        if (advance_frame_and_dispatch()) --state_158; return;
    case 254:
        scale_x = static_cast<float>(scale_x - 0.1f);
        if (scale_x < 1.0) scale_x = 1.0f;
        scale_y = scale_x;
        if (fade_latch_174 == 0.0) {
            if (color_alpha < 245) color_alpha += 10;
            else color_alpha = 255;
        } else {
            if (color_alpha > 20) color_alpha -= 20;
            else { --state_158; return; }
        }
        if (g_weather_forecast != 14) fade_latch_174 = 1.0f;
        if (advance_frame_and_dispatch()) --state_158; return;
    case 255:
        if (fade_latch_174 == 0.0) {
            scale_x = static_cast<float>(scale_x - 0.25);
            scale_y = scale_x;
            if (scale_x <= 1.0) {
                if (color_alpha <= 240) color_alpha += 15;
                else color_alpha = 255;
                scale_x = 1.0f; scale_y = 1.0f; fade_latch_174 = 1.0f;
            }
        } else {
            fade_latch_174 = static_cast<float>(fade_latch_174 + 1.0);
            if (fade_latch_174 >= 90.0) {
                scale_y = static_cast<float>(scale_y * 0.95f);
                scale_x = static_cast<float>(scale_x + 0.1f);
            if (color_alpha <= 15) { --state_158; return; }
            color_alpha -= 15;
            }
        }
        if (g_announced_weather == 14) {
            if (color_alpha < 245) color_alpha += 10;
            else color_alpha = 255;
        } else {
            if (color_alpha > 20) color_alpha -= 20;
            else { --state_158; return; }
        }
        if (advance_frame_and_dispatch()) --state_158; return;
    case 260:
        if (sequence_time == 0) emit_info_effect_6609c0(263,position_x,static_cast<float>(position_y-10.0),1,1);
        if (g_announced_weather == 15) {
            if (color_alpha < 245) color_alpha += 10;
            else color_alpha = 255;
            if (sequence_time % 60 == 0) emit_info_effect_6609c0(261,position_x,position_y,1,2);
        } else {
            if (color_alpha <= 10) { --state_158; return; }
            color_alpha -= 10;
        }
        if (advance_frame_and_dispatch()) --state_158; return;
    case 263:
        scale_x = static_cast<float>(scale_x - 0.1f);
        if (scale_x < 1.0) scale_x = 1.0f;
        scale_y = scale_x;
        if (g_announced_weather == 15) {
            if (color_alpha < 245) color_alpha += 10;
            else color_alpha = 255;
        } else {
            if (color_alpha > 20) color_alpha -= 20;
            else { --state_158; return; }
        }
        if (advance_frame_and_dispatch()) --state_158; return;
    case 264:
        scale_x = static_cast<float>(scale_x - 0.1f);
        if (scale_x < 1.0) scale_x = 1.0f;
        scale_y = scale_x;
        if (g_weather_forecast == 15) {
            if (color_alpha < 245) color_alpha += 10;
            else color_alpha = 255;
        } else {
            if (color_alpha > 20) color_alpha -= 20;
            else { --state_158; return; }
        }
        if (advance_frame_and_dispatch()) --state_158; return;
    case 270:
        if (sequence_time == 0) {
            emit_info_effect_6609c0(273,position_x,static_cast<float>(position_y-10.0),1,1);
            --state_158;
            return;
        }
        if (advance_frame_and_dispatch()) --state_158; return;
    case 273:
        if (g_announced_weather == 16 && g_weather_forecast == 16) {
            if (color_alpha < 240) color_alpha += 15;
            else color_alpha = 255;
        } else {
            if (color_alpha > 20) color_alpha -= 20;
            else { --state_158; return; }
        }
        if (advance_frame_and_dispatch()) --state_158; return;
    case 274:
        scale_x = static_cast<float>(scale_x - 0.1f);
        if (scale_x < 1.0) scale_x = 1.0f;
        scale_y = scale_x;
        if (g_weather_forecast == 16) {
            if (color_alpha < 245) color_alpha += 10;
            else color_alpha = 255;
        } else {
            if (color_alpha > 20) color_alpha -= 20;
            else { --state_158; return; }
        }
        if (advance_frame_and_dispatch()) --state_158; return;
    case 900: case 901: case 902: case 903:
    case 904: case 905: case 906: case 907:
    case 908: case 909: case 910: case 911:
    case 912: case 913: case 914: case 915:
    case 916: case 917: case 918: case 919:
    case 920: case 921: case 922:
        fade_late_info_effect(frame_timer, color_alpha, state_158);
        if (frame_timer < 30) {
            const float angle = static_cast<float>(frame_timer * 3.0);
            position_x = static_cast<float>(
                (1.0 - lookup_orientation_sine_quantized_abs(angle)) * 480.0 + 640.0);
        }
        if (advance_frame_and_dispatch()) --state_158;
        return;
    default: return;
    }
}
}
