#include "audio/IndexedSoundEvents.hpp"
#include "battle/GameMode.hpp"
#include "battle/WeatherIds.hpp"
#include "battle/effects/EffectObjectHierarchy.hpp"
namespace th105 {
extern int g_announced_weather;
extern int g_weather_forecast;
extern int g_weather;
float __cdecl lookup_orientation_cosine_quantized_abs(float);
float __cdecl lookup_orientation_sine_quantized_abs(float);
static inline void fade_late_info_effect(
    const short &frame, unsigned char &alpha, int &state)
{
    if (frame > 150) {
        alpha -= 5;
        if (alpha == 0) --state;
    }
}

} // namespace th105

using namespace th105;

void InfoEffectObject::update_action()
{
    switch (current_action) {
    case SpiritOrbCrushed:
        scale_x = static_cast<float>(scale_x + 0.2f);
        scale_y = static_cast<float>(scale_y + 0.2f);
        if (advance_frame_and_dispatch()) --active; return;
    case SpiritOrbRestored:
        if (sequence_time == 0) dispatch_indexed_event_member(SystemSoundOrbRestored);
        if (advance_frame_and_dispatch()) --active; return;
    case FirstRoundIntro: case SecondRoundIntro: case FinalRoundIntro: case StoryRoundIntro:
        if (sequence_time == 0) emit_info_effect(20,position_x,position_y,1,1);
        if (sequence_time < 15) {
            scale_x = static_cast<float>(lookup_orientation_cosine_quantized_abs(static_cast<float>(sequence_time * 6.0)) + 1.0);
            scale_y = scale_x;
        } else {
            scale_x = static_cast<float>(scale_x - 0.001f);
            scale_y = static_cast<float>(scale_y - 0.001f);
            if (sequence_time == 90) {
                emit_info_effect(RoundStartCue,position_x,position_y,1,1);
                emit_info_effect(21,position_x,position_y,1,1);
                goto retire_before_advancing;
            }
        }
        if (advance_frame_and_dispatch()) --active; return;
    case RoundStartCue: {
        if (sequence_time == 30) set_round_start_request(1);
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
            if (color_alpha < 15) { --active; return; }
            color_alpha -= 15;
        }
        if (advance_frame_and_dispatch()) --active; return;
    }
    case RoundKnockoutBanner: {
        if (sequence_time == 0) {
            emit_info_effect(KnockoutBurst,position_x,position_y,1,1);
            dispatch_indexed_event_member(SystemSoundKnockoutBurst);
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
            if (color_alpha < 15) { --active; return; }
            color_alpha -= 15;
        }
        if (advance_frame_and_dispatch()) --active; return;
    }
    case MatchKnockoutBanner: {
        if (sequence_time == 0) {
            emit_info_effect(KnockoutBurst,position_x,position_y,1,1);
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
            if (color_alpha < 15) { --active; return; }
            color_alpha -= 15;
        }
        if (advance_frame_and_dispatch()) --active; return;
    }
    case StoryKnockoutBanner: {
        if (sequence_time == 0) {
            emit_info_effect(KnockoutBurst,position_x,position_y,1,1);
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
            if (color_alpha < 15) { --active; return; }
            color_alpha -= 15;
        }
        if (advance_frame_and_dispatch()) --active; return;
    }
    case 20:
        scale_x = static_cast<float>(scale_x + 0.001f);
        scale_y = static_cast<float>(scale_y + 0.001f);
        if (sequence_time == 90) { --active; return; }
        if (advance_frame_and_dispatch()) --active; return;
    case 21: case KnockoutBurst:
        scale_x = static_cast<float>(scale_x + 0.3f);
        scale_y = static_cast<float>(scale_y + 0.3f);
        if (color_alpha < 15) { --active; return; }
        color_alpha -= 15;
        if (advance_frame_and_dispatch()) --active; return;
    case 30: case 31:
        color_alpha =
            static_cast<unsigned char>(127.0 - lookup_orientation_cosine_quantized_abs(
                                                   static_cast<float>(sequence_time * 12.0)) *
                                                   127.0);
        ++sequence_time;
        return;
    case FirstCardReadyGlow: case FollowingCardReadyGlow:
        if (advance_frame_and_dispatch()) --active; return;
    case 100:
        if (sequence_time == 0) {
            emit_info_effect(103,position_x,static_cast<float>(position_y-10.0),1,1);
            if (g_announced_weather == WEATHER_SUNNY && g_weather != WEATHER_NONE &&
                get_game_mode() != GAME_MODE_STORY) {
                emit_info_effect(105, 320.0f, 120.0f, 1, 1);
            }
        }
        if (fade_timer == 0.0) {
            if (color_alpha < 245) color_alpha += 10;
            else color_alpha = 255;
            if (sequence_time % 60 == 0) emit_info_effect(101,position_x,position_y,1,2);
        } else {
            if (color_alpha > 10) {
                color_alpha -= 10;
            } else {
                --active;
                return;
            }
        }
        if (g_announced_weather != WEATHER_SUNNY) fade_timer = 1.0f;
        if (advance_frame_and_dispatch()) --active;
        return;

    // Keep this return after case 100 so VC8 shares it with the low-action fade exits.
    retire_before_advancing:
        --active;
        return;
    case 101:
    case 111:
    case 121:
    case 131:
    case 141:
    case 151:
    case 161:
    case 171:
    case 181:
    case 191:
    case 201:
    case 211:
    case 221:
    case 231:
    case 241:
    case 251:
    case 261:
        color_alpha = static_cast<unsigned char>(lookup_orientation_sine_quantized_abs(static_cast<float>(3 * sequence_time)) * 255.0);
        scale_x = static_cast<float>(scale_x + 0.01f);
        scale_y = scale_x;
        if (sequence_time >= 60) { --active; return; }
        if (advance_frame_and_dispatch()) --active; return;
    case 102:
    case 112:
    case 122:
    case 132:
    case 142:
    case 152:
    case 162:
    case 172:
    case 182:
    case 192:
    case 202:
    case 212:
    case 222:
    case 232:
    case 242:
    case 252:
    case 262:
        if (color_alpha <= 10) {
            --active;
            return;
        }
        color_alpha -= 10;
        if (sequence_time >= 30) sequence_time = 30;
        scale_x = static_cast<float>(lookup_orientation_sine_quantized_abs(static_cast<float>(3 * sequence_time)) * 20.0 + 1.0);
        scale_y = scale_x;
        if (advance_frame_and_dispatch()) --active; return;
    case 103:
        scale_x = static_cast<float>(scale_x - 0.1f);
        if (scale_x < 1.0) scale_x = 1.0f;
        scale_y = scale_x;
        if (fade_timer == 0.0) {
            if (color_alpha < 245) color_alpha += 10;
            else color_alpha = 255;
        } else {
            if (color_alpha > 20) color_alpha -= 20;
            else { --active; return; }
        }
        if (g_announced_weather != WEATHER_SUNNY) fade_timer = 1.0f;
        if (advance_frame_and_dispatch()) --active; return;
    case 104:
        scale_x = static_cast<float>(scale_x - 0.1f);
        if (scale_x < 1.0) scale_x = 1.0f;
        scale_y = scale_x;
        if (fade_timer == 0.0) {
            if (color_alpha < 245) color_alpha += 10;
            else color_alpha = 255;
        } else {
            if (color_alpha > 20) color_alpha -= 20;
            else { --active; return; }
        }
        if (g_weather_forecast != WEATHER_SUNNY) fade_timer = 1.0f;
        if (advance_frame_and_dispatch()) --active; return;
    case 105:
        if (fade_timer == 0.0) {
            scale_x = static_cast<float>(scale_x - 0.25);
            scale_y = scale_x;
            if (scale_x <= 1.0) {
                if (color_alpha <= 240) color_alpha += 15;
                else color_alpha = 255;
                scale_x = 1.0f; scale_y = 1.0f; fade_timer = 1.0f;
            }
        } else {
            fade_timer = static_cast<float>(fade_timer + 1.0);
            if (fade_timer >= 90.0) {
                scale_y = static_cast<float>(scale_y * 0.95f);
                scale_x = static_cast<float>(scale_x + 0.1f);
            if (color_alpha <= 15) { --active; return; }
            color_alpha -= 15;
            }
        }
        if (g_announced_weather == WEATHER_SUNNY) {
            if (color_alpha < 245) color_alpha += 10;
            else color_alpha = 255;
        } else {
            if (color_alpha > 20) color_alpha -= 20;
            else { --active; return; }
        }
        if (advance_frame_and_dispatch()) --active; return;
    case 110:
        if (sequence_time == 0) {
            emit_info_effect(113,position_x,static_cast<float>(position_y-10.0),1,1);
            if (g_weather == WEATHER_DRIZZLE) emit_info_effect(115,320.0f,120.0f,1,1);
        }
        if (fade_timer == 0.0) {
            if (color_alpha < 245) color_alpha += 10;
            else color_alpha = 255;
            if (sequence_time % 60 == 0) emit_info_effect(111,position_x,position_y,1,2);
        } else {
            if (color_alpha <= 10) { --active; return; }
            color_alpha -= 10;
        }
        if (g_announced_weather != WEATHER_DRIZZLE) fade_timer = 1.0f;
        if (advance_frame_and_dispatch()) --active; return;
    case 113:
        scale_x = static_cast<float>(scale_x - 0.1f);
        if (scale_x < 1.0) scale_x = 1.0f;
        scale_y = scale_x;
        if (fade_timer == 0.0) {
            if (color_alpha < 245) color_alpha += 10;
            else color_alpha = 255;
        } else {
            if (color_alpha > 20) color_alpha -= 20;
            else { --active; return; }
        }
        if (g_announced_weather != WEATHER_DRIZZLE) fade_timer = 1.0f;
        if (advance_frame_and_dispatch()) --active; return;
    case 114:
        scale_x = static_cast<float>(scale_x - 0.1f);
        if (scale_x < 1.0) scale_x = 1.0f;
        scale_y = scale_x;
        if (fade_timer == 0.0) {
            if (color_alpha < 245) color_alpha += 10;
            else color_alpha = 255;
        } else {
            if (color_alpha > 20) color_alpha -= 20;
            else { --active; return; }
        }
        if (g_weather_forecast != WEATHER_DRIZZLE) fade_timer = 1.0f;
        if (advance_frame_and_dispatch()) --active; return;
    case 115:
        if (fade_timer == 0.0) {
            scale_x = static_cast<float>(scale_x - 0.25);
            scale_y = scale_x;
            if (scale_x <= 1.0) {
                if (color_alpha <= 240) color_alpha += 15;
                else color_alpha = 255;
                scale_x = 1.0f; scale_y = 1.0f; fade_timer = 1.0f;
            }
        } else {
            fade_timer = static_cast<float>(fade_timer + 1.0);
            if (fade_timer >= 90.0) {
                scale_y = static_cast<float>(scale_y * 0.95f);
                scale_x = static_cast<float>(scale_x + 0.1f);
            if (color_alpha <= 15) { --active; return; }
            color_alpha -= 15;
            }
        }
        if (g_announced_weather == WEATHER_DRIZZLE) {
            if (color_alpha < 245) color_alpha += 10;
            else color_alpha = 255;
        } else {
            if (color_alpha > 20) color_alpha -= 20;
            else { --active; return; }
        }
        if (advance_frame_and_dispatch()) --active; return;
    case 120:
        if (sequence_time == 0) {
            emit_info_effect(123,position_x,static_cast<float>(position_y-10.0),1,1);
            if (g_weather == WEATHER_CLOUDY) emit_info_effect(125,320.0f,120.0f,1,1);
        }
        if (fade_timer == 0.0) {
            if (color_alpha < 245) color_alpha += 10;
            else color_alpha = 255;
            if (sequence_time % 60 == 0) emit_info_effect(121,position_x,position_y,1,2);
        } else {
            if (color_alpha <= 10) { --active; return; }
            color_alpha -= 10;
        }
        if (g_announced_weather != WEATHER_CLOUDY) fade_timer = 1.0f;
        if (advance_frame_and_dispatch()) --active; return;
    case 123:
        scale_x = static_cast<float>(scale_x - 0.1f);
        if (scale_x < 1.0) scale_x = 1.0f;
        scale_y = scale_x;
        if (fade_timer == 0.0) {
            if (color_alpha < 245) color_alpha += 10;
            else color_alpha = 255;
        } else {
            if (color_alpha > 20) color_alpha -= 20;
            else { --active; return; }
        }
        if (g_announced_weather != WEATHER_CLOUDY) fade_timer = 1.0f;
        if (advance_frame_and_dispatch()) --active; return;
    case 124:
        scale_x = static_cast<float>(scale_x - 0.1f);
        if (scale_x < 1.0) scale_x = 1.0f;
        scale_y = scale_x;
        if (fade_timer == 0.0) {
            if (color_alpha < 245) color_alpha += 10;
            else color_alpha = 255;
        } else {
            if (color_alpha > 20) color_alpha -= 20;
            else { --active; return; }
        }
        if (g_weather_forecast != WEATHER_CLOUDY) fade_timer = 1.0f;
        if (advance_frame_and_dispatch()) --active; return;
    case 125:
        if (fade_timer == 0.0) {
            scale_x = static_cast<float>(scale_x - 0.25);
            scale_y = scale_x;
            if (scale_x <= 1.0) {
                if (color_alpha <= 240) color_alpha += 15;
                else color_alpha = 255;
                scale_x = 1.0f; scale_y = 1.0f; fade_timer = 1.0f;
            }
        } else {
            fade_timer = static_cast<float>(fade_timer + 1.0);
            if (fade_timer >= 90.0) {
                scale_y = static_cast<float>(scale_y * 0.95f);
                scale_x = static_cast<float>(scale_x + 0.1f);
            if (color_alpha <= 15) { --active; return; }
            color_alpha -= 15;
            }
        }
        if (g_announced_weather == WEATHER_CLOUDY) {
            if (color_alpha < 245) color_alpha += 10;
            else color_alpha = 255;
        } else {
            if (color_alpha > 20) color_alpha -= 20;
            else { --active; return; }
        }
        if (advance_frame_and_dispatch()) --active; return;
    case 130:
        if (sequence_time == 0) {
            emit_info_effect(133,position_x,static_cast<float>(position_y-10.0),1,1);
            if (g_weather == WEATHER_BLUE_SKY) emit_info_effect(135,320.0f,120.0f,1,1);
        }
        if (fade_timer == 0.0) {
            if (color_alpha < 245) color_alpha += 10;
            else color_alpha = 255;
            if (sequence_time % 60 == 0) emit_info_effect(131,position_x,position_y,1,2);
        } else {
            if (color_alpha <= 10) { --active; return; }
            color_alpha -= 10;
        }
        if (g_announced_weather != WEATHER_BLUE_SKY) fade_timer = 1.0f;
        if (advance_frame_and_dispatch()) --active; return;
    case 133:
        scale_x = static_cast<float>(scale_x - 0.1f);
        if (scale_x < 1.0) scale_x = 1.0f;
        scale_y = scale_x;
        if (fade_timer == 0.0) {
            if (color_alpha < 245) color_alpha += 10;
            else color_alpha = 255;
        } else {
            if (color_alpha > 20) color_alpha -= 20;
            else { --active; return; }
        }
        if (g_announced_weather != WEATHER_BLUE_SKY) fade_timer = 1.0f;
        if (advance_frame_and_dispatch()) --active; return;
    case 134:
        scale_x = static_cast<float>(scale_x - 0.1f);
        if (scale_x < 1.0) scale_x = 1.0f;
        scale_y = scale_x;
        if (fade_timer == 0.0) {
            if (color_alpha < 245) color_alpha += 10;
            else color_alpha = 255;
        } else {
            if (color_alpha > 20) color_alpha -= 20;
            else { --active; return; }
        }
        if (g_weather_forecast != WEATHER_BLUE_SKY) fade_timer = 1.0f;
        if (advance_frame_and_dispatch()) --active; return;
    case 135:
        if (fade_timer == 0.0) {
            scale_x = static_cast<float>(scale_x - 0.25);
            scale_y = scale_x;
            if (scale_x <= 1.0) {
                if (color_alpha <= 240) color_alpha += 15;
                else color_alpha = 255;
                scale_x = 1.0f; scale_y = 1.0f; fade_timer = 1.0f;
            }
        } else {
            fade_timer = static_cast<float>(fade_timer + 1.0);
            if (fade_timer >= 90.0) {
                scale_y = static_cast<float>(scale_y * 0.95f);
                scale_x = static_cast<float>(scale_x + 0.1f);
            if (color_alpha <= 15) { --active; return; }
            color_alpha -= 15;
            }
        }
        if (g_announced_weather == WEATHER_BLUE_SKY) {
            if (color_alpha < 245) color_alpha += 10;
            else color_alpha = 255;
        } else {
            if (color_alpha > 20) color_alpha -= 20;
            else { --active; return; }
        }
        if (advance_frame_and_dispatch()) --active; return;
    case 140:
        if (sequence_time == 0) {
            emit_info_effect(143,position_x,static_cast<float>(position_y-10.0),1,1);
            if (g_weather == WEATHER_HAIL) emit_info_effect(145,320.0f,120.0f,1,1);
        }
        if (fade_timer == 0.0) {
            if (color_alpha < 245) color_alpha += 10;
            else color_alpha = 255;
            if (sequence_time % 60 == 0) emit_info_effect(141,position_x,position_y,1,2);
        } else {
            if (color_alpha <= 10) { --active; return; }
            color_alpha -= 10;
        }
        if (g_announced_weather != WEATHER_HAIL) fade_timer = 1.0f;
        if (advance_frame_and_dispatch()) --active; return;
    case 143:
        scale_x = static_cast<float>(scale_x - 0.1f);
        if (scale_x < 1.0) scale_x = 1.0f;
        scale_y = scale_x;
        if (fade_timer == 0.0) {
            if (color_alpha < 245) color_alpha += 10;
            else color_alpha = 255;
        } else {
            if (color_alpha > 20) color_alpha -= 20;
            else { --active; return; }
        }
        if (g_announced_weather != WEATHER_HAIL) fade_timer = 1.0f;
        if (advance_frame_and_dispatch()) --active; return;
    case 144:
        scale_x = static_cast<float>(scale_x - 0.1f);
        if (scale_x < 1.0) scale_x = 1.0f;
        scale_y = scale_x;
        if (fade_timer == 0.0) {
            if (color_alpha < 245) color_alpha += 10;
            else color_alpha = 255;
        } else {
            if (color_alpha > 20) color_alpha -= 20;
            else { --active; return; }
        }
        if (g_weather_forecast != WEATHER_HAIL) fade_timer = 1.0f;
        if (advance_frame_and_dispatch()) --active; return;
    case 145:
        if (fade_timer == 0.0) {
            scale_x = static_cast<float>(scale_x - 0.25);
            scale_y = scale_x;
            if (scale_x <= 1.0) {
                if (color_alpha <= 240) color_alpha += 15;
                else color_alpha = 255;
                scale_x = 1.0f; scale_y = 1.0f; fade_timer = 1.0f;
            }
        } else {
            fade_timer = static_cast<float>(fade_timer + 1.0);
            if (fade_timer >= 90.0) {
                scale_y = static_cast<float>(scale_y * 0.95f);
                scale_x = static_cast<float>(scale_x + 0.1f);
            if (color_alpha <= 15) { --active; return; }
            color_alpha -= 15;
            }
        }
        if (g_announced_weather == WEATHER_HAIL) {
            if (color_alpha < 245) color_alpha += 10;
            else color_alpha = 255;
        } else {
            if (color_alpha > 20) color_alpha -= 20;
            else { --active; return; }
        }
        if (advance_frame_and_dispatch()) --active; return;
    case 150:
        if (sequence_time == 0) {
            emit_info_effect(153,position_x,static_cast<float>(position_y-10.0),1,1);
            if (g_weather == WEATHER_SPRING_HAZE) emit_info_effect(155,320.0f,120.0f,1,1);
        }
        if (fade_timer == 0.0) {
            if (color_alpha < 245) color_alpha += 10;
            else color_alpha = 255;
            if (sequence_time % 60 == 0) emit_info_effect(151,position_x,position_y,1,2);
        } else {
            if (color_alpha <= 10) { --active; return; }
            color_alpha -= 10;
        }
        if (g_announced_weather != WEATHER_SPRING_HAZE) fade_timer = 1.0f;
        if (advance_frame_and_dispatch()) --active; return;
    case 153:
        scale_x = static_cast<float>(scale_x - 0.1f);
        if (scale_x < 1.0) scale_x = 1.0f;
        scale_y = scale_x;
        if (fade_timer == 0.0) {
            if (color_alpha < 245) color_alpha += 10;
            else color_alpha = 255;
        } else {
            if (color_alpha > 20) color_alpha -= 20;
            else { --active; return; }
        }
        if (g_announced_weather != WEATHER_SPRING_HAZE) fade_timer = 1.0f;
        if (advance_frame_and_dispatch()) --active; return;
    case 154:
        scale_x = static_cast<float>(scale_x - 0.1f);
        if (scale_x < 1.0) scale_x = 1.0f;
        scale_y = scale_x;
        if (fade_timer == 0.0) {
            if (color_alpha < 245) color_alpha += 10;
            else color_alpha = 255;
        } else {
            if (color_alpha > 20) color_alpha -= 20;
            else { --active; return; }
        }
        if (g_weather_forecast != WEATHER_SPRING_HAZE) fade_timer = 1.0f;
        if (advance_frame_and_dispatch()) --active; return;
    case 155:
        if (fade_timer == 0.0) {
            scale_x = static_cast<float>(scale_x - 0.25);
            scale_y = scale_x;
            if (scale_x <= 1.0) {
                if (color_alpha <= 240) color_alpha += 15;
                else color_alpha = 255;
                scale_x = 1.0f; scale_y = 1.0f; fade_timer = 1.0f;
            }
        } else {
            fade_timer = static_cast<float>(fade_timer + 1.0);
            if (fade_timer >= 90.0) {
                scale_y = static_cast<float>(scale_y * 0.95f);
                scale_x = static_cast<float>(scale_x + 0.1f);
            if (color_alpha <= 15) { --active; return; }
            color_alpha -= 15;
            }
        }
        if (g_announced_weather == WEATHER_SPRING_HAZE) {
            if (color_alpha < 245) color_alpha += 10;
            else color_alpha = 255;
        } else {
            if (color_alpha > 20) color_alpha -= 20;
            else { --active; return; }
        }
        if (advance_frame_and_dispatch()) --active; return;
    case 160:
        if (sequence_time == 0) {
            emit_info_effect(163,position_x,static_cast<float>(position_y-10.0),1,1);
            if (g_weather == WEATHER_HEAVY_FOG) emit_info_effect(165,320.0f,120.0f,1,1);
        }
        if (fade_timer == 0.0) {
            if (color_alpha < 245) color_alpha += 10;
            else color_alpha = 255;
            if (sequence_time % 60 == 0) emit_info_effect(161,position_x,position_y,1,2);
        } else {
            if (color_alpha <= 10) { --active; return; }
            color_alpha -= 10;
        }
        if (g_announced_weather != WEATHER_HEAVY_FOG) fade_timer = 1.0f;
        if (advance_frame_and_dispatch()) --active; return;
    case 163:
        scale_x = static_cast<float>(scale_x - 0.1f);
        if (scale_x < 1.0) scale_x = 1.0f;
        scale_y = scale_x;
        if (fade_timer == 0.0) {
            if (color_alpha < 245) color_alpha += 10;
            else color_alpha = 255;
        } else {
            if (color_alpha > 20) color_alpha -= 20;
            else { --active; return; }
        }
        if (g_announced_weather != WEATHER_HEAVY_FOG) fade_timer = 1.0f;
        if (advance_frame_and_dispatch()) --active; return;
    case 164:
        scale_x = static_cast<float>(scale_x - 0.1f);
        if (scale_x < 1.0) scale_x = 1.0f;
        scale_y = scale_x;
        if (fade_timer == 0.0) {
            if (color_alpha < 245) color_alpha += 10;
            else color_alpha = 255;
        } else {
            if (color_alpha > 20) color_alpha -= 20;
            else { --active; return; }
        }
        if (g_weather_forecast != WEATHER_HEAVY_FOG) fade_timer = 1.0f;
        if (advance_frame_and_dispatch()) --active; return;
    case 165:
        if (fade_timer == 0.0) {
            scale_x = static_cast<float>(scale_x - 0.25);
            scale_y = scale_x;
            if (scale_x <= 1.0) {
                if (color_alpha <= 240) color_alpha += 15;
                else color_alpha = 255;
                scale_x = 1.0f; scale_y = 1.0f; fade_timer = 1.0f;
            }
        } else {
            fade_timer = static_cast<float>(fade_timer + 1.0);
            if (fade_timer >= 90.0) {
                scale_y = static_cast<float>(scale_y * 0.95f);
                scale_x = static_cast<float>(scale_x + 0.1f);
            if (color_alpha <= 15) { --active; return; }
            color_alpha -= 15;
            }
        }
        if (g_announced_weather == WEATHER_HEAVY_FOG) {
            if (color_alpha < 245) color_alpha += 10;
            else color_alpha = 255;
        } else {
            if (color_alpha > 20) color_alpha -= 20;
            else { --active; return; }
        }
        if (advance_frame_and_dispatch()) --active; return;
    case 170:
        if (sequence_time == 0) {
            emit_info_effect(173,position_x,static_cast<float>(position_y-10.0),1,1);
            if (g_weather == WEATHER_SNOW) emit_info_effect(175,320.0f,120.0f,1,1);
        }
        if (fade_timer == 0.0) {
            if (color_alpha < 245) color_alpha += 10;
            else color_alpha = 255;
            if (sequence_time % 60 == 0) emit_info_effect(171,position_x,position_y,1,2);
        } else {
            if (color_alpha <= 10) { --active; return; }
            color_alpha -= 10;
        }
        if (g_announced_weather != WEATHER_SNOW) fade_timer = 1.0f;
        if (advance_frame_and_dispatch()) --active; return;
    case 173:
        scale_x = static_cast<float>(scale_x - 0.1f);
        if (scale_x < 1.0) scale_x = 1.0f;
        scale_y = scale_x;
        if (fade_timer == 0.0) {
            if (color_alpha < 245) color_alpha += 10;
            else color_alpha = 255;
        } else {
            if (color_alpha > 20) color_alpha -= 20;
            else { --active; return; }
        }
        if (g_announced_weather != WEATHER_SNOW) fade_timer = 1.0f;
        if (advance_frame_and_dispatch()) --active; return;
    case 174:
        scale_x = static_cast<float>(scale_x - 0.1f);
        if (scale_x < 1.0) scale_x = 1.0f;
        scale_y = scale_x;
        if (fade_timer == 0.0) {
            if (color_alpha < 245) color_alpha += 10;
            else color_alpha = 255;
        } else {
            if (color_alpha > 20) color_alpha -= 20;
            else { --active; return; }
        }
        if (g_weather_forecast != WEATHER_SNOW) fade_timer = 1.0f;
        if (advance_frame_and_dispatch()) --active; return;
    case 175:
        if (fade_timer == 0.0) {
            scale_x = static_cast<float>(scale_x - 0.25);
            scale_y = scale_x;
            if (scale_x <= 1.0) {
                if (color_alpha <= 240) color_alpha += 15;
                else color_alpha = 255;
                scale_x = 1.0f; scale_y = 1.0f; fade_timer = 1.0f;
            }
        } else {
            fade_timer = static_cast<float>(fade_timer + 1.0);
            if (fade_timer >= 90.0) {
                scale_y = static_cast<float>(scale_y * 0.95f);
                scale_x = static_cast<float>(scale_x + 0.1f);
            if (color_alpha <= 15) { --active; return; }
            color_alpha -= 15;
            }
        }
        if (g_announced_weather == WEATHER_SNOW) {
            if (color_alpha < 245) color_alpha += 10;
            else color_alpha = 255;
        } else {
            if (color_alpha > 20) color_alpha -= 20;
            else { --active; return; }
        }
        if (advance_frame_and_dispatch()) --active; return;
    case 180:
        if (sequence_time == 0) {
            emit_info_effect(183,position_x,static_cast<float>(position_y-10.0),1,1);
            if (g_weather == WEATHER_SUNSHOWER) emit_info_effect(185,320.0f,120.0f,1,1);
        }
        if (fade_timer == 0.0) {
            if (color_alpha < 245) color_alpha += 10;
            else color_alpha = 255;
            if (sequence_time % 60 == 0) emit_info_effect(181,position_x,position_y,1,2);
        } else {
            if (color_alpha <= 10) { --active; return; }
            color_alpha -= 10;
        }
        if (g_announced_weather != WEATHER_SUNSHOWER) fade_timer = 1.0f;
        if (advance_frame_and_dispatch()) --active; return;
    case 183:
        scale_x = static_cast<float>(scale_x - 0.1f);
        if (scale_x < 1.0) scale_x = 1.0f;
        scale_y = scale_x;
        if (fade_timer == 0.0) {
            if (color_alpha < 245) color_alpha += 10;
            else color_alpha = 255;
        } else {
            if (color_alpha > 20) color_alpha -= 20;
            else { --active; return; }
        }
        if (g_announced_weather != WEATHER_SUNSHOWER) fade_timer = 1.0f;
        if (advance_frame_and_dispatch()) --active; return;
    case 184:
        scale_x = static_cast<float>(scale_x - 0.1f);
        if (scale_x < 1.0) scale_x = 1.0f;
        scale_y = scale_x;
        if (fade_timer == 0.0) {
            if (color_alpha < 245) color_alpha += 10;
            else color_alpha = 255;
        } else {
            if (color_alpha > 20) color_alpha -= 20;
            else { --active; return; }
        }
        if (g_weather_forecast != WEATHER_SUNSHOWER) fade_timer = 1.0f;
        if (advance_frame_and_dispatch()) --active; return;
    case 185:
        if (fade_timer == 0.0) {
            scale_x = static_cast<float>(scale_x - 0.25);
            scale_y = scale_x;
            if (scale_x <= 1.0) {
                if (color_alpha <= 240) color_alpha += 15;
                else color_alpha = 255;
                scale_x = 1.0f; scale_y = 1.0f; fade_timer = 1.0f;
            }
        } else {
            fade_timer = static_cast<float>(fade_timer + 1.0);
            if (fade_timer >= 90.0) {
                scale_y = static_cast<float>(scale_y * 0.95f);
                scale_x = static_cast<float>(scale_x + 0.1f);
            if (color_alpha <= 15) { --active; return; }
            color_alpha -= 15;
            }
        }
        if (g_announced_weather == WEATHER_SUNSHOWER) {
            if (color_alpha < 245) color_alpha += 10;
            else color_alpha = 255;
        } else {
            if (color_alpha > 20) color_alpha -= 20;
            else { --active; return; }
        }
        if (advance_frame_and_dispatch()) --active; return;
    case 190:
        if (sequence_time == 0) {
            emit_info_effect(193,position_x,static_cast<float>(position_y-10.0),1,1);
            if (g_weather == WEATHER_SPRINKLE) emit_info_effect(195,320.0f,120.0f,1,1);
        }
        if (fade_timer == 0.0) {
            if (color_alpha < 245) color_alpha += 10;
            else color_alpha = 255;
            if (sequence_time % 60 == 0) emit_info_effect(191,position_x,position_y,1,2);
        } else {
            if (color_alpha <= 10) { --active; return; }
            color_alpha -= 10;
        }
        if (g_announced_weather != WEATHER_SPRINKLE) fade_timer = 1.0f;
        if (advance_frame_and_dispatch()) --active; return;
    case 193:
        scale_x = static_cast<float>(scale_x - 0.1f);
        if (scale_x < 1.0) scale_x = 1.0f;
        scale_y = scale_x;
        if (fade_timer == 0.0) {
            if (color_alpha < 245) color_alpha += 10;
            else color_alpha = 255;
        } else {
            if (color_alpha > 20) color_alpha -= 20;
            else { --active; return; }
        }
        if (g_announced_weather != WEATHER_SPRINKLE) fade_timer = 1.0f;
        if (advance_frame_and_dispatch()) --active; return;
    case 194:
        scale_x = static_cast<float>(scale_x - 0.1f);
        if (scale_x < 1.0) scale_x = 1.0f;
        scale_y = scale_x;
        if (fade_timer == 0.0) {
            if (color_alpha < 245) color_alpha += 10;
            else color_alpha = 255;
        } else {
            if (color_alpha > 20) color_alpha -= 20;
            else { --active; return; }
        }
        if (g_weather_forecast != WEATHER_SPRINKLE) fade_timer = 1.0f;
        if (advance_frame_and_dispatch()) --active; return;
    case 195:
        if (fade_timer == 0.0) {
            scale_x = static_cast<float>(scale_x - 0.25);
            scale_y = scale_x;
            if (scale_x <= 1.0) {
                if (color_alpha <= 240) color_alpha += 15;
                else color_alpha = 255;
                scale_x = 1.0f; scale_y = 1.0f; fade_timer = 1.0f;
            }
        } else {
            fade_timer = static_cast<float>(fade_timer + 1.0);
            if (fade_timer >= 90.0) {
                scale_y = static_cast<float>(scale_y * 0.95f);
                scale_x = static_cast<float>(scale_x + 0.1f);
            if (color_alpha <= 15) { --active; return; }
            color_alpha -= 15;
            }
        }
        if (g_announced_weather == WEATHER_SPRINKLE) {
            if (color_alpha < 245) color_alpha += 10;
            else color_alpha = 255;
        } else {
            if (color_alpha > 20) color_alpha -= 20;
            else { --active; return; }
        }
        if (advance_frame_and_dispatch()) --active; return;
    case 200:
        if (sequence_time == 0) {
            emit_info_effect(203,position_x,static_cast<float>(position_y-10.0),1,1);
            if (g_weather == WEATHER_FIRST_HIT_BOOST) emit_info_effect(205,320.0f,120.0f,1,1);
        }
        if (fade_timer == 0.0) {
            if (color_alpha < 245) color_alpha += 10;
            else color_alpha = 255;
            if (sequence_time % 60 == 0) emit_info_effect(201,position_x,position_y,1,2);
        } else {
            if (color_alpha <= 10) { --active; return; }
            color_alpha -= 10;
        }
        if (g_announced_weather != WEATHER_FIRST_HIT_BOOST) fade_timer = 1.0f;
        if (advance_frame_and_dispatch()) --active; return;
    case 203:
        scale_x = static_cast<float>(scale_x - 0.1f);
        if (scale_x < 1.0) scale_x = 1.0f;
        scale_y = scale_x;
        if (fade_timer == 0.0) {
            if (color_alpha < 245) color_alpha += 10;
            else color_alpha = 255;
        } else {
            if (color_alpha > 20) color_alpha -= 20;
            else { --active; return; }
        }
        if (g_announced_weather != WEATHER_FIRST_HIT_BOOST) fade_timer = 1.0f;
        if (advance_frame_and_dispatch()) --active; return;
    case 204:
        scale_x = static_cast<float>(scale_x - 0.1f);
        if (scale_x < 1.0) scale_x = 1.0f;
        scale_y = scale_x;
        if (fade_timer == 0.0) {
            if (color_alpha < 245) color_alpha += 10;
            else color_alpha = 255;
        } else {
            if (color_alpha > 20) color_alpha -= 20;
            else { --active; return; }
        }
        if (g_weather_forecast != WEATHER_FIRST_HIT_BOOST) fade_timer = 1.0f;
        if (advance_frame_and_dispatch()) --active; return;
    case 205:
        if (fade_timer == 0.0) {
            scale_x = static_cast<float>(scale_x - 0.25);
            scale_y = scale_x;
            if (scale_x <= 1.0) {
                if (color_alpha <= 240) color_alpha += 15;
                else color_alpha = 255;
                scale_x = 1.0f; scale_y = 1.0f; fade_timer = 1.0f;
            }
        } else {
            fade_timer = static_cast<float>(fade_timer + 1.0);
            if (fade_timer >= 90.0) {
                scale_y = static_cast<float>(scale_y * 0.95f);
                scale_x = static_cast<float>(scale_x + 0.1f);
            if (color_alpha <= 15) { --active; return; }
            color_alpha -= 15;
            }
        }
        if (g_announced_weather == WEATHER_FIRST_HIT_BOOST) {
            if (color_alpha < 245) color_alpha += 10;
            else color_alpha = 255;
        } else {
            if (color_alpha > 20) color_alpha -= 20;
            else { --active; return; }
        }
        if (advance_frame_and_dispatch()) --active; return;
    case 210:
        if (sequence_time == 0) {
            emit_info_effect(213,position_x,static_cast<float>(position_y-10.0),1,1);
            if (g_announced_weather == WEATHER_WIND_AND_RAIN && g_weather != WEATHER_NONE &&
                get_game_mode() != GAME_MODE_STORY)
                emit_info_effect(215, 320.0f, 120.0f, 1, 1);
        }
        if (fade_timer == 0.0) {
            if (color_alpha < 245) color_alpha += 10;
            else color_alpha = 255;
            if (sequence_time % 60 == 0) emit_info_effect(211,position_x,position_y,1,2);
        } else {
            if (color_alpha <= 10) { --active; return; }
            color_alpha -= 10;
        }
        if (g_announced_weather != WEATHER_WIND_AND_RAIN) fade_timer = 1.0f;
        if (advance_frame_and_dispatch()) --active; return;
    case 213:
        scale_x = static_cast<float>(scale_x - 0.1f);
        if (scale_x < 1.0) scale_x = 1.0f;
        scale_y = scale_x;
        if (fade_timer == 0.0) {
            if (color_alpha < 245) color_alpha += 10;
            else color_alpha = 255;
        } else {
            if (color_alpha > 20) color_alpha -= 20;
            else { --active; return; }
        }
        if (g_announced_weather != WEATHER_WIND_AND_RAIN) fade_timer = 1.0f;
        if (advance_frame_and_dispatch()) --active; return;
    case 214:
        scale_x = static_cast<float>(scale_x - 0.1f);
        if (scale_x < 1.0) scale_x = 1.0f;
        scale_y = scale_x;
        if (fade_timer == 0.0) {
            if (color_alpha < 245) color_alpha += 10;
            else color_alpha = 255;
        } else {
            if (color_alpha > 20) color_alpha -= 20;
            else { --active; return; }
        }
        if (g_weather_forecast != WEATHER_WIND_AND_RAIN) fade_timer = 1.0f;
        if (advance_frame_and_dispatch()) --active; return;
    case 215:
        if (fade_timer == 0.0) {
            scale_x = static_cast<float>(scale_x - 0.25);
            scale_y = scale_x;
            if (scale_x <= 1.0) {
                if (color_alpha <= 240) color_alpha += 15;
                else color_alpha = 255;
                scale_x = 1.0f; scale_y = 1.0f; fade_timer = 1.0f;
            }
        } else {
            fade_timer = static_cast<float>(fade_timer + 1.0);
            if (fade_timer >= 90.0) {
                scale_y = static_cast<float>(scale_y * 0.95f);
                scale_x = static_cast<float>(scale_x + 0.1f);
            if (color_alpha <= 15) { --active; return; }
            color_alpha -= 15;
            }
        }
        if (g_announced_weather == WEATHER_WIND_AND_RAIN) {
            if (color_alpha < 245) color_alpha += 10;
            else color_alpha = 255;
        } else {
            if (color_alpha > 20) color_alpha -= 20;
            else { --active; return; }
        }
        if (advance_frame_and_dispatch()) --active; return;
    case 220:
        if (sequence_time == 0) {
            emit_info_effect(223,position_x,static_cast<float>(position_y-10.0),1,1);
            if (g_weather == WEATHER_MOUNTAIN_VAPOR) emit_info_effect(225,320.0f,120.0f,1,1);
        }
        if (fade_timer == 0.0) {
            if (color_alpha < 245) color_alpha += 10;
            else color_alpha = 255;
            if (sequence_time % 60 == 0) emit_info_effect(221,position_x,position_y,1,2);
        } else {
            if (color_alpha <= 10) { --active; return; }
            color_alpha -= 10;
        }
        if (g_announced_weather != WEATHER_MOUNTAIN_VAPOR) fade_timer = 1.0f;
        if (advance_frame_and_dispatch()) --active; return;
    case 223:
        scale_x = static_cast<float>(scale_x - 0.1f);
        if (scale_x < 1.0) scale_x = 1.0f;
        scale_y = scale_x;
        if (fade_timer == 0.0) {
            if (color_alpha < 245) color_alpha += 10;
            else color_alpha = 255;
        } else {
            if (color_alpha > 20) color_alpha -= 20;
            else { --active; return; }
        }
        if (g_announced_weather != WEATHER_MOUNTAIN_VAPOR) fade_timer = 1.0f;
        if (advance_frame_and_dispatch()) --active; return;
    case 224:
        scale_x = static_cast<float>(scale_x - 0.1f);
        if (scale_x < 1.0) scale_x = 1.0f;
        scale_y = scale_x;
        if (fade_timer == 0.0) {
            if (color_alpha < 245) color_alpha += 10;
            else color_alpha = 255;
        } else {
            if (color_alpha > 20) color_alpha -= 20;
            else { --active; return; }
        }
        if (g_weather_forecast != WEATHER_MOUNTAIN_VAPOR) fade_timer = 1.0f;
        if (advance_frame_and_dispatch()) --active; return;
    case 225:
        if (fade_timer == 0.0) {
            scale_x = static_cast<float>(scale_x - 0.25);
            scale_y = scale_x;
            if (scale_x <= 1.0) {
                if (color_alpha <= 240) color_alpha += 15;
                else color_alpha = 255;
                scale_x = 1.0f; scale_y = 1.0f; fade_timer = 1.0f;
            }
        } else {
            fade_timer = static_cast<float>(fade_timer + 1.0);
            if (fade_timer >= 90.0) {
                scale_y = static_cast<float>(scale_y * 0.95f);
                scale_x = static_cast<float>(scale_x + 0.1f);
            if (color_alpha <= 15) { --active; return; }
            color_alpha -= 15;
            }
        }
        if (g_announced_weather == WEATHER_MOUNTAIN_VAPOR) {
            if (color_alpha < 245) color_alpha += 10;
            else color_alpha = 255;
        } else {
            if (color_alpha > 20) color_alpha -= 20;
            else { --active; return; }
        }
        if (advance_frame_and_dispatch()) --active; return;
    case 230:
        if (sequence_time == 0) {
            emit_info_effect(233,position_x,static_cast<float>(position_y-10.0),1,1);
            if (g_weather == WEATHER_RIVER_MIST) emit_info_effect(235,320.0f,120.0f,1,1);
        }
        if (fade_timer == 0.0) {
            if (color_alpha < 245) color_alpha += 10;
            else color_alpha = 255;
            if (sequence_time % 60 == 0) emit_info_effect(231,position_x,position_y,1,2);
        } else {
            if (color_alpha <= 10) { --active; return; }
            color_alpha -= 10;
        }
        if (g_announced_weather != WEATHER_RIVER_MIST) fade_timer = 1.0f;
        if (advance_frame_and_dispatch()) --active; return;
    case 233:
        scale_x = static_cast<float>(scale_x - 0.1f);
        if (scale_x < 1.0) scale_x = 1.0f;
        scale_y = scale_x;
        if (fade_timer == 0.0) {
            if (color_alpha < 245) color_alpha += 10;
            else color_alpha = 255;
        } else {
            if (color_alpha > 20) color_alpha -= 20;
            else { --active; return; }
        }
        if (g_announced_weather != WEATHER_RIVER_MIST) fade_timer = 1.0f;
        if (advance_frame_and_dispatch()) --active; return;
    case 234:
        scale_x = static_cast<float>(scale_x - 0.1f);
        if (scale_x < 1.0) scale_x = 1.0f;
        scale_y = scale_x;
        if (fade_timer == 0.0) {
            if (color_alpha < 245) color_alpha += 10;
            else color_alpha = 255;
        } else {
            if (color_alpha > 20) color_alpha -= 20;
            else { --active; return; }
        }
        if (g_weather_forecast != WEATHER_RIVER_MIST) fade_timer = 1.0f;
        if (advance_frame_and_dispatch()) --active; return;
    case 235:
        if (fade_timer == 0.0) {
            scale_x = static_cast<float>(scale_x - 0.25);
            scale_y = scale_x;
            if (scale_x <= 1.0) {
                if (color_alpha <= 240) color_alpha += 15;
                else color_alpha = 255;
                scale_x = 1.0f; scale_y = 1.0f; fade_timer = 1.0f;
            }
        } else {
            fade_timer = static_cast<float>(fade_timer + 1.0);
            if (fade_timer >= 90.0) {
                scale_y = static_cast<float>(scale_y * 0.95f);
                scale_x = static_cast<float>(scale_x + 0.1f);
            if (color_alpha <= 15) { --active; return; }
            color_alpha -= 15;
            }
        }
        if (g_announced_weather == WEATHER_RIVER_MIST) {
            if (color_alpha < 245) color_alpha += 10;
            else color_alpha = 255;
        } else {
            if (color_alpha > 20) color_alpha -= 20;
            else { --active; return; }
        }
        if (advance_frame_and_dispatch()) --active; return;
    case 240:
        if (sequence_time == 0) {
            emit_info_effect(243,position_x,static_cast<float>(position_y-10.0),1,1);
            if (g_weather == WEATHER_TYPHOON) emit_info_effect(245,320.0f,120.0f,1,1);
        }
        if (fade_timer == 0.0) {
            if (color_alpha < 245) color_alpha += 10;
            else color_alpha = 255;
            if (sequence_time % 60 == 0) emit_info_effect(241,position_x,position_y,1,2);
        } else {
            if (color_alpha <= 10) { --active; return; }
            color_alpha -= 10;
        }
        if (g_announced_weather != WEATHER_TYPHOON) fade_timer = 1.0f;
        if (advance_frame_and_dispatch()) --active; return;
    case 243:
        scale_x = static_cast<float>(scale_x - 0.1f);
        if (scale_x < 1.0) scale_x = 1.0f;
        scale_y = scale_x;
        if (fade_timer == 0.0) {
            if (color_alpha < 245) color_alpha += 10;
            else color_alpha = 255;
        } else {
            if (color_alpha > 20) color_alpha -= 20;
            else { --active; return; }
        }
        if (g_announced_weather != WEATHER_TYPHOON) fade_timer = 1.0f;
        if (advance_frame_and_dispatch()) --active; return;
    case 244:
        scale_x = static_cast<float>(scale_x - 0.1f);
        if (scale_x < 1.0) scale_x = 1.0f;
        scale_y = scale_x;
        if (fade_timer == 0.0) {
            if (color_alpha < 245) color_alpha += 10;
            else color_alpha = 255;
        } else {
            if (color_alpha > 20) color_alpha -= 20;
            else { --active; return; }
        }
        if (g_weather_forecast != WEATHER_TYPHOON) fade_timer = 1.0f;
        if (advance_frame_and_dispatch()) --active; return;
    case 245:
        if (fade_timer == 0.0) {
            scale_x = static_cast<float>(scale_x - 0.25);
            scale_y = scale_x;
            if (scale_x <= 1.0) {
                if (color_alpha <= 240) color_alpha += 15;
                else color_alpha = 255;
                scale_x = 1.0f; scale_y = 1.0f; fade_timer = 1.0f;
            }
        } else {
            fade_timer = static_cast<float>(fade_timer + 1.0);
            if (fade_timer >= 90.0) {
                scale_y = static_cast<float>(scale_y * 0.95f);
                scale_x = static_cast<float>(scale_x + 0.1f);
            if (color_alpha <= 15) { --active; return; }
            color_alpha -= 15;
            }
        }
        if (g_announced_weather == WEATHER_TYPHOON) {
            if (color_alpha < 245) color_alpha += 10;
            else color_alpha = 255;
        } else {
            if (color_alpha > 20) color_alpha -= 20;
            else { --active; return; }
        }
        if (advance_frame_and_dispatch()) --active; return;
    case 250:
        if (sequence_time == 0) {
            emit_info_effect(253,position_x,static_cast<float>(position_y-10.0),1,1);
            if (g_announced_weather == WEATHER_RANDOM && g_weather != WEATHER_NONE &&
                get_game_mode() != GAME_MODE_STORY)
                emit_info_effect(255, 320.0f, 120.0f, 1, 1);
        }
        if (fade_timer == 0.0) {
            if (color_alpha < 245) color_alpha += 10;
            else color_alpha = 255;
            if (sequence_time % 60 == 0) emit_info_effect(251,position_x,position_y,1,2);
        } else {
            if (color_alpha <= 10) { --active; return; }
            color_alpha -= 10;
        }
        if (g_announced_weather != WEATHER_RANDOM) fade_timer = 1.0f;
        if (advance_frame_and_dispatch()) --active; return;
    case 253:
        scale_x = static_cast<float>(scale_x - 0.1f);
        if (scale_x < 1.0) scale_x = 1.0f;
        scale_y = scale_x;
        if (fade_timer == 0.0) {
            if (color_alpha < 245) color_alpha += 10;
            else color_alpha = 255;
        } else {
            if (color_alpha > 20) color_alpha -= 20;
            else { --active; return; }
        }
        if (g_announced_weather != WEATHER_RANDOM) fade_timer = 1.0f;
        if (advance_frame_and_dispatch()) --active; return;
    case 254:
        scale_x = static_cast<float>(scale_x - 0.1f);
        if (scale_x < 1.0) scale_x = 1.0f;
        scale_y = scale_x;
        if (fade_timer == 0.0) {
            if (color_alpha < 245) color_alpha += 10;
            else color_alpha = 255;
        } else {
            if (color_alpha > 20) color_alpha -= 20;
            else { --active; return; }
        }
        if (g_weather_forecast != WEATHER_RANDOM) fade_timer = 1.0f;
        if (advance_frame_and_dispatch()) --active; return;
    case 255:
        if (fade_timer == 0.0) {
            scale_x = static_cast<float>(scale_x - 0.25);
            scale_y = scale_x;
            if (scale_x <= 1.0) {
                if (color_alpha <= 240) color_alpha += 15;
                else color_alpha = 255;
                scale_x = 1.0f; scale_y = 1.0f; fade_timer = 1.0f;
            }
        } else {
            fade_timer = static_cast<float>(fade_timer + 1.0);
            if (fade_timer >= 90.0) {
                scale_y = static_cast<float>(scale_y * 0.95f);
                scale_x = static_cast<float>(scale_x + 0.1f);
            if (color_alpha <= 15) { --active; return; }
            color_alpha -= 15;
            }
        }
        if (g_announced_weather == WEATHER_RANDOM) {
            if (color_alpha < 245) color_alpha += 10;
            else color_alpha = 255;
        } else {
            if (color_alpha > 20) color_alpha -= 20;
            else { --active; return; }
        }
        if (advance_frame_and_dispatch()) --active; return;
    case 260:
        if (sequence_time == 0) emit_info_effect(263,position_x,static_cast<float>(position_y-10.0),1,1);
        if (g_announced_weather == WEATHER_TENSHI_FINALE) {
            if (color_alpha < 245) color_alpha += 10;
            else color_alpha = 255;
            if (sequence_time % 60 == 0) emit_info_effect(261,position_x,position_y,1,2);
        } else {
            if (color_alpha <= 10) { --active; return; }
            color_alpha -= 10;
        }
        if (advance_frame_and_dispatch()) --active; return;
    case 263:
        scale_x = static_cast<float>(scale_x - 0.1f);
        if (scale_x < 1.0) scale_x = 1.0f;
        scale_y = scale_x;
        if (g_announced_weather == WEATHER_TENSHI_FINALE) {
            if (color_alpha < 245) color_alpha += 10;
            else color_alpha = 255;
        } else {
            if (color_alpha > 20) color_alpha -= 20;
            else { --active; return; }
        }
        if (advance_frame_and_dispatch()) --active; return;
    case 264:
        scale_x = static_cast<float>(scale_x - 0.1f);
        if (scale_x < 1.0) scale_x = 1.0f;
        scale_y = scale_x;
        if (g_weather_forecast == WEATHER_TENSHI_FINALE) {
            if (color_alpha < 245) color_alpha += 10;
            else color_alpha = 255;
        } else {
            if (color_alpha > 20) color_alpha -= 20;
            else { --active; return; }
        }
        if (advance_frame_and_dispatch()) --active; return;
    case 270:
        if (sequence_time == 0) {
            emit_info_effect(273,position_x,static_cast<float>(position_y-10.0),1,1);
            --active;
            return;
        }
        if (advance_frame_and_dispatch()) --active; return;
    case 273:
        if (g_announced_weather == WEATHER_NONE && g_weather_forecast == WEATHER_NONE) {
            if (color_alpha < 240) color_alpha += 15;
            else color_alpha = 255;
        } else {
            if (color_alpha > 20) color_alpha -= 20;
            else { --active; return; }
        }
        if (advance_frame_and_dispatch()) --active; return;
    case 274:
        scale_x = static_cast<float>(scale_x - 0.1f);
        if (scale_x < 1.0) scale_x = 1.0f;
        scale_y = scale_x;
        if (g_weather_forecast == WEATHER_NONE) {
            if (color_alpha < 245) color_alpha += 10;
            else color_alpha = 255;
        } else {
            if (color_alpha > 20) color_alpha -= 20;
            else { --active; return; }
        }
        if (advance_frame_and_dispatch()) --active; return;
    case 900: case 901: case 902: case 903:
    case 904: case 905: case 906: case 907:
    case 908: case 909: case 910: case 911:
    case 912: case 913: case 914: case 915:
    case 916: case 917: case 918: case 919:
    case 920: case 921: case 922:
        fade_late_info_effect(frame_timer, color_alpha, active);
        if (frame_timer < 30) {
            const float angle = static_cast<float>(frame_timer * 3.0);
            position_x = static_cast<float>(
                (1.0 - lookup_orientation_sine_quantized_abs(angle)) * 480.0 + 640.0);
        }
        if (advance_frame_and_dispatch()) --active;
        return;
    default: return;
    }
}
