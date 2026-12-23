#include "battle/effects/EffectIds.hpp"
#include "audio/IndexedSoundEvents.hpp"
#include "battle/GameMode.hpp"
#include "battle/WeatherIds.hpp"
#include "battle/effects/EffectObjectHierarchy.hpp"
#include "battle/BattleState.hpp"
#include "engine/AngleLookup.hpp"
namespace th105 {
static inline void fade_late_info_effect(const short &frame, unsigned char &alpha, int &state)
{
    if (frame > 150) {
        alpha -= 5;
        if (alpha == 0)
            --state;
    }
}

} // namespace th105

using namespace th105;

void InfoEffectObject::update_action()
{
    switch (current_action) {
    case SpiritOrbCrushed:
        scale_x = scale_x + 0.2f;
        scale_y = scale_y + 0.2f;
        if (advance_frame_and_dispatch())
            --active;
        return;
    case SpiritOrbRestored:
        if (sequence_time == 0)
            dispatch_indexed_event_member(SystemSoundOrbRestored);
        if (advance_frame_and_dispatch())
            --active;
        return;
    case FirstRoundIntro:
    case SecondRoundIntro:
    case FinalRoundIntro:
    case StoryRoundIntro:
        if (sequence_time == 0)
            emit_info_effect(InfoEffectObject::RoundNumberBanner, position_x, position_y, 1, 1);
        if (sequence_time < 15) {
            scale_x = lookup_orientation_cosine_quantized_abs(sequence_time * 6.0) + 1.0;
            scale_y = scale_x;
        } else {
            scale_x = scale_x - 0.001f;
            scale_y = scale_y - 0.001f;
            if (sequence_time == 90) {
                emit_info_effect(RoundStartCue, position_x, position_y, 1, 1);
                emit_info_effect(InfoEffectObject::FightBanner, position_x, position_y, 1, 1);
                goto retire_before_advancing;
            }
        }
        if (advance_frame_and_dispatch())
            --active;
        return;
    case RoundStartCue: {
        if (sequence_time == 30)
            set_round_start_request(1);
        if (scale_x <= 1.5) {
            scale_x = scale_x + 0.2f;
            scale_y = scale_y + 0.2f;
        } else {
            scale_x = scale_x + 0.001f;
            scale_y = scale_y + 0.001f;
        }
        if (sequence_time >= 30) {
            scale_x = scale_x + 0.5;
            scale_y = scale_y + 0.5;
            if (color_alpha < 15) {
                --active;
                return;
            }
            color_alpha -= 15;
        }
        if (advance_frame_and_dispatch())
            --active;
        return;
    }
    case RoundKnockoutBanner: {
        if (sequence_time == 0) {
            emit_info_effect(KnockoutBurst, position_x, position_y, 1, 1);
            dispatch_indexed_event_member(SystemSoundKnockoutBurst);
        }
        if (scale_x <= 1.5) {
            scale_x = scale_x + 0.2f;
            scale_y = scale_y + 0.2f;
        } else {
            scale_x = scale_x + 0.001f;
            scale_y = scale_y + 0.001f;
        }
        if (sequence_time >= 60) {
            scale_x = scale_x + 0.5;
            scale_y = scale_y + 0.5;
            if (color_alpha < 15) {
                --active;
                return;
            }
            color_alpha -= 15;
        }
        if (advance_frame_and_dispatch())
            --active;
        return;
    }
    case MatchKnockoutBanner: {
        if (sequence_time == 0) {
            emit_info_effect(KnockoutBurst, position_x, position_y, 1, 1);
        }
        if (scale_x <= 2.0) {
            scale_x = scale_x + 0.2f;
            scale_y = scale_y + 0.2f;
        } else {
            scale_x = scale_x + 0.001f;
            scale_y = scale_y + 0.001f;
        }
        if (sequence_time >= 120) {
            scale_x = scale_x + 0.5;
            scale_y = scale_y + 0.5;
            if (color_alpha < 15) {
                --active;
                return;
            }
            color_alpha -= 15;
        }
        if (advance_frame_and_dispatch())
            --active;
        return;
    }
    case StoryKnockoutBanner: {
        if (sequence_time == 0) {
            emit_info_effect(KnockoutBurst, position_x, position_y, 1, 1);
        }
        if (scale_x <= 1.5) {
            scale_x = scale_x + 0.2f;
            scale_y = scale_y + 0.2f;
        } else {
            scale_x = scale_x + 0.001f;
            scale_y = scale_y + 0.001f;
        }
        if (sequence_time >= 60) {
            scale_x = scale_x + 0.5;
            scale_y = scale_y + 0.5;
            if (color_alpha < 15) {
                --active;
                return;
            }
            color_alpha -= 15;
        }
        if (advance_frame_and_dispatch())
            --active;
        return;
    }
    case RoundNumberBanner:
        scale_x = scale_x + 0.001f;
        scale_y = scale_y + 0.001f;
        if (sequence_time == 90) {
            --active;
            return;
        }
        if (advance_frame_and_dispatch())
            --active;
        return;
    case FightBanner:
    case KnockoutBurst:
        scale_x = scale_x + 0.3f;
        scale_y = scale_y + 0.3f;
        if (color_alpha < 15) {
            --active;
            return;
        }
        color_alpha -= 15;
        if (advance_frame_and_dispatch())
            --active;
        return;
    case CardAuraLarge:
    case CardAuraSmall:
        color_alpha = 127.0 - lookup_orientation_cosine_quantized_abs(sequence_time * 12.0) * 127.0;
        ++sequence_time;
        return;
    case FirstCardReadyGlow:
    case FollowingCardReadyGlow:
        if (advance_frame_and_dispatch())
            --active;
        return;
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_SUNNY:
        if (sequence_time == 0) {
            emit_info_effect(WeatherDisplayFirst + WeatherDisplayStride * WEATHER_SUNNY + 3,
                             position_x, position_y - 10.0, 1, 1);
            if (g_announced_weather == WEATHER_SUNNY && g_weather != WEATHER_NONE &&
                get_game_mode() != GAME_MODE_STORY) {
                emit_info_effect(WeatherDisplayFirst + WeatherDisplayStride * WEATHER_SUNNY + 5,
                                 320.0f, 120.0f, 1, 1);
            }
        }
        if (fade_timer == 0.0) {
            if (color_alpha < 245)
                color_alpha += 10;
            else
                color_alpha = 255;
            if (sequence_time % 60 == 0)
                emit_info_effect(WeatherDisplayFirst + WeatherDisplayStride * WEATHER_SUNNY + 1,
                                 position_x, position_y, 1, 2);
        } else {
            if (color_alpha > 10) {
                color_alpha -= 10;
            } else {
                --active;
                return;
            }
        }
        if (g_announced_weather != WEATHER_SUNNY)
            fade_timer = 1.0f;
        if (advance_frame_and_dispatch())
            --active;
        return;

    // Keep this return after case 100 so VC8 shares it with the low-action fade exits.
    retire_before_advancing:
        --active;
        return;
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_SUNNY + 1:
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_DRIZZLE + 1:
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_CLOUDY + 1:
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_BLUE_SKY + 1:
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_HAIL + 1:
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_SPRING_HAZE + 1:
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_HEAVY_FOG + 1:
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_SNOW + 1:
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_SUNSHOWER + 1:
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_SPRINKLE + 1:
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_WIND_AND_RAIN + 1:
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_MOUNTAIN_VAPOR + 1:
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_RIVER_MIST + 1:
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_TYPHOON + 1:
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_RANDOM + 1:
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_TENSHI_FINALE + 1:
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_NONE + 1:
        color_alpha = lookup_orientation_sine_quantized_abs(3 * sequence_time) * 255.0;
        scale_x = scale_x + 0.01f;
        scale_y = scale_x;
        if (sequence_time >= 60) {
            --active;
            return;
        }
        if (advance_frame_and_dispatch())
            --active;
        return;
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_SUNNY + 2:
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_DRIZZLE + 2:
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_CLOUDY + 2:
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_BLUE_SKY + 2:
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_HAIL + 2:
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_SPRING_HAZE + 2:
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_HEAVY_FOG + 2:
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_SNOW + 2:
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_SUNSHOWER + 2:
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_SPRINKLE + 2:
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_WIND_AND_RAIN + 2:
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_MOUNTAIN_VAPOR + 2:
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_RIVER_MIST + 2:
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_TYPHOON + 2:
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_RANDOM + 2:
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_TENSHI_FINALE + 2:
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_NONE + 2:
        if (color_alpha <= 10) {
            --active;
            return;
        }
        color_alpha -= 10;
        if (sequence_time >= 30)
            sequence_time = 30;
        scale_x = lookup_orientation_sine_quantized_abs(3 * sequence_time) * 20.0 + 1.0;
        scale_y = scale_x;
        if (advance_frame_and_dispatch())
            --active;
        return;
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_SUNNY + 3:
        scale_x = scale_x - 0.1f;
        if (scale_x < 1.0)
            scale_x = 1.0f;
        scale_y = scale_x;
        if (fade_timer == 0.0) {
            if (color_alpha < 245)
                color_alpha += 10;
            else
                color_alpha = 255;
        } else {
            if (color_alpha > 20)
                color_alpha -= 20;
            else {
                --active;
                return;
            }
        }
        if (g_announced_weather != WEATHER_SUNNY)
            fade_timer = 1.0f;
        if (advance_frame_and_dispatch())
            --active;
        return;
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_SUNNY + 4:
        scale_x = scale_x - 0.1f;
        if (scale_x < 1.0)
            scale_x = 1.0f;
        scale_y = scale_x;
        if (fade_timer == 0.0) {
            if (color_alpha < 245)
                color_alpha += 10;
            else
                color_alpha = 255;
        } else {
            if (color_alpha > 20)
                color_alpha -= 20;
            else {
                --active;
                return;
            }
        }
        if (g_weather_forecast != WEATHER_SUNNY)
            fade_timer = 1.0f;
        if (advance_frame_and_dispatch())
            --active;
        return;
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_SUNNY + 5:
        if (fade_timer == 0.0) {
            scale_x = scale_x - 0.25;
            scale_y = scale_x;
            if (scale_x <= 1.0) {
                if (color_alpha <= 240)
                    color_alpha += 15;
                else
                    color_alpha = 255;
                scale_x = 1.0f;
                scale_y = 1.0f;
                fade_timer = 1.0f;
            }
        } else {
            fade_timer = fade_timer + 1.0;
            if (fade_timer >= 90.0) {
                scale_y = scale_y * 0.95f;
                scale_x = scale_x + 0.1f;
                if (color_alpha <= 15) {
                    --active;
                    return;
                }
                color_alpha -= 15;
            }
        }
        if (g_announced_weather == WEATHER_SUNNY) {
            if (color_alpha < 245)
                color_alpha += 10;
            else
                color_alpha = 255;
        } else {
            if (color_alpha > 20)
                color_alpha -= 20;
            else {
                --active;
                return;
            }
        }
        if (advance_frame_and_dispatch())
            --active;
        return;
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_DRIZZLE:
        if (sequence_time == 0) {
            emit_info_effect(WeatherDisplayFirst + WeatherDisplayStride * WEATHER_DRIZZLE + 3,
                             position_x, position_y - 10.0, 1, 1);
            if (g_weather == WEATHER_DRIZZLE)
                emit_info_effect(WeatherDisplayFirst + WeatherDisplayStride * WEATHER_DRIZZLE + 5,
                                 320.0f, 120.0f, 1, 1);
        }
        if (fade_timer == 0.0) {
            if (color_alpha < 245)
                color_alpha += 10;
            else
                color_alpha = 255;
            if (sequence_time % 60 == 0)
                emit_info_effect(WeatherDisplayFirst + WeatherDisplayStride * WEATHER_DRIZZLE + 1,
                                 position_x, position_y, 1, 2);
        } else {
            if (color_alpha <= 10) {
                --active;
                return;
            }
            color_alpha -= 10;
        }
        if (g_announced_weather != WEATHER_DRIZZLE)
            fade_timer = 1.0f;
        if (advance_frame_and_dispatch())
            --active;
        return;
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_DRIZZLE + 3:
        scale_x = scale_x - 0.1f;
        if (scale_x < 1.0)
            scale_x = 1.0f;
        scale_y = scale_x;
        if (fade_timer == 0.0) {
            if (color_alpha < 245)
                color_alpha += 10;
            else
                color_alpha = 255;
        } else {
            if (color_alpha > 20)
                color_alpha -= 20;
            else {
                --active;
                return;
            }
        }
        if (g_announced_weather != WEATHER_DRIZZLE)
            fade_timer = 1.0f;
        if (advance_frame_and_dispatch())
            --active;
        return;
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_DRIZZLE + 4:
        scale_x = scale_x - 0.1f;
        if (scale_x < 1.0)
            scale_x = 1.0f;
        scale_y = scale_x;
        if (fade_timer == 0.0) {
            if (color_alpha < 245)
                color_alpha += 10;
            else
                color_alpha = 255;
        } else {
            if (color_alpha > 20)
                color_alpha -= 20;
            else {
                --active;
                return;
            }
        }
        if (g_weather_forecast != WEATHER_DRIZZLE)
            fade_timer = 1.0f;
        if (advance_frame_and_dispatch())
            --active;
        return;
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_DRIZZLE + 5:
        if (fade_timer == 0.0) {
            scale_x = scale_x - 0.25;
            scale_y = scale_x;
            if (scale_x <= 1.0) {
                if (color_alpha <= 240)
                    color_alpha += 15;
                else
                    color_alpha = 255;
                scale_x = 1.0f;
                scale_y = 1.0f;
                fade_timer = 1.0f;
            }
        } else {
            fade_timer = fade_timer + 1.0;
            if (fade_timer >= 90.0) {
                scale_y = scale_y * 0.95f;
                scale_x = scale_x + 0.1f;
                if (color_alpha <= 15) {
                    --active;
                    return;
                }
                color_alpha -= 15;
            }
        }
        if (g_announced_weather == WEATHER_DRIZZLE) {
            if (color_alpha < 245)
                color_alpha += 10;
            else
                color_alpha = 255;
        } else {
            if (color_alpha > 20)
                color_alpha -= 20;
            else {
                --active;
                return;
            }
        }
        if (advance_frame_and_dispatch())
            --active;
        return;
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_CLOUDY:
        if (sequence_time == 0) {
            emit_info_effect(WeatherDisplayFirst + WeatherDisplayStride * WEATHER_CLOUDY + 3,
                             position_x, position_y - 10.0, 1, 1);
            if (g_weather == WEATHER_CLOUDY)
                emit_info_effect(WeatherDisplayFirst + WeatherDisplayStride * WEATHER_CLOUDY + 5,
                                 320.0f, 120.0f, 1, 1);
        }
        if (fade_timer == 0.0) {
            if (color_alpha < 245)
                color_alpha += 10;
            else
                color_alpha = 255;
            if (sequence_time % 60 == 0)
                emit_info_effect(WeatherDisplayFirst + WeatherDisplayStride * WEATHER_CLOUDY + 1,
                                 position_x, position_y, 1, 2);
        } else {
            if (color_alpha <= 10) {
                --active;
                return;
            }
            color_alpha -= 10;
        }
        if (g_announced_weather != WEATHER_CLOUDY)
            fade_timer = 1.0f;
        if (advance_frame_and_dispatch())
            --active;
        return;
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_CLOUDY + 3:
        scale_x = scale_x - 0.1f;
        if (scale_x < 1.0)
            scale_x = 1.0f;
        scale_y = scale_x;
        if (fade_timer == 0.0) {
            if (color_alpha < 245)
                color_alpha += 10;
            else
                color_alpha = 255;
        } else {
            if (color_alpha > 20)
                color_alpha -= 20;
            else {
                --active;
                return;
            }
        }
        if (g_announced_weather != WEATHER_CLOUDY)
            fade_timer = 1.0f;
        if (advance_frame_and_dispatch())
            --active;
        return;
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_CLOUDY + 4:
        scale_x = scale_x - 0.1f;
        if (scale_x < 1.0)
            scale_x = 1.0f;
        scale_y = scale_x;
        if (fade_timer == 0.0) {
            if (color_alpha < 245)
                color_alpha += 10;
            else
                color_alpha = 255;
        } else {
            if (color_alpha > 20)
                color_alpha -= 20;
            else {
                --active;
                return;
            }
        }
        if (g_weather_forecast != WEATHER_CLOUDY)
            fade_timer = 1.0f;
        if (advance_frame_and_dispatch())
            --active;
        return;
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_CLOUDY + 5:
        if (fade_timer == 0.0) {
            scale_x = scale_x - 0.25;
            scale_y = scale_x;
            if (scale_x <= 1.0) {
                if (color_alpha <= 240)
                    color_alpha += 15;
                else
                    color_alpha = 255;
                scale_x = 1.0f;
                scale_y = 1.0f;
                fade_timer = 1.0f;
            }
        } else {
            fade_timer = fade_timer + 1.0;
            if (fade_timer >= 90.0) {
                scale_y = scale_y * 0.95f;
                scale_x = scale_x + 0.1f;
                if (color_alpha <= 15) {
                    --active;
                    return;
                }
                color_alpha -= 15;
            }
        }
        if (g_announced_weather == WEATHER_CLOUDY) {
            if (color_alpha < 245)
                color_alpha += 10;
            else
                color_alpha = 255;
        } else {
            if (color_alpha > 20)
                color_alpha -= 20;
            else {
                --active;
                return;
            }
        }
        if (advance_frame_and_dispatch())
            --active;
        return;
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_BLUE_SKY:
        if (sequence_time == 0) {
            emit_info_effect(WeatherDisplayFirst + WeatherDisplayStride * WEATHER_BLUE_SKY + 3,
                             position_x, position_y - 10.0, 1, 1);
            if (g_weather == WEATHER_BLUE_SKY)
                emit_info_effect(WeatherDisplayFirst + WeatherDisplayStride * WEATHER_BLUE_SKY + 5,
                                 320.0f, 120.0f, 1, 1);
        }
        if (fade_timer == 0.0) {
            if (color_alpha < 245)
                color_alpha += 10;
            else
                color_alpha = 255;
            if (sequence_time % 60 == 0)
                emit_info_effect(WeatherDisplayFirst + WeatherDisplayStride * WEATHER_BLUE_SKY + 1,
                                 position_x, position_y, 1, 2);
        } else {
            if (color_alpha <= 10) {
                --active;
                return;
            }
            color_alpha -= 10;
        }
        if (g_announced_weather != WEATHER_BLUE_SKY)
            fade_timer = 1.0f;
        if (advance_frame_and_dispatch())
            --active;
        return;
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_BLUE_SKY + 3:
        scale_x = scale_x - 0.1f;
        if (scale_x < 1.0)
            scale_x = 1.0f;
        scale_y = scale_x;
        if (fade_timer == 0.0) {
            if (color_alpha < 245)
                color_alpha += 10;
            else
                color_alpha = 255;
        } else {
            if (color_alpha > 20)
                color_alpha -= 20;
            else {
                --active;
                return;
            }
        }
        if (g_announced_weather != WEATHER_BLUE_SKY)
            fade_timer = 1.0f;
        if (advance_frame_and_dispatch())
            --active;
        return;
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_BLUE_SKY + 4:
        scale_x = scale_x - 0.1f;
        if (scale_x < 1.0)
            scale_x = 1.0f;
        scale_y = scale_x;
        if (fade_timer == 0.0) {
            if (color_alpha < 245)
                color_alpha += 10;
            else
                color_alpha = 255;
        } else {
            if (color_alpha > 20)
                color_alpha -= 20;
            else {
                --active;
                return;
            }
        }
        if (g_weather_forecast != WEATHER_BLUE_SKY)
            fade_timer = 1.0f;
        if (advance_frame_and_dispatch())
            --active;
        return;
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_BLUE_SKY + 5:
        if (fade_timer == 0.0) {
            scale_x = scale_x - 0.25;
            scale_y = scale_x;
            if (scale_x <= 1.0) {
                if (color_alpha <= 240)
                    color_alpha += 15;
                else
                    color_alpha = 255;
                scale_x = 1.0f;
                scale_y = 1.0f;
                fade_timer = 1.0f;
            }
        } else {
            fade_timer = fade_timer + 1.0;
            if (fade_timer >= 90.0) {
                scale_y = scale_y * 0.95f;
                scale_x = scale_x + 0.1f;
                if (color_alpha <= 15) {
                    --active;
                    return;
                }
                color_alpha -= 15;
            }
        }
        if (g_announced_weather == WEATHER_BLUE_SKY) {
            if (color_alpha < 245)
                color_alpha += 10;
            else
                color_alpha = 255;
        } else {
            if (color_alpha > 20)
                color_alpha -= 20;
            else {
                --active;
                return;
            }
        }
        if (advance_frame_and_dispatch())
            --active;
        return;
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_HAIL:
        if (sequence_time == 0) {
            emit_info_effect(WeatherDisplayFirst + WeatherDisplayStride * WEATHER_HAIL + 3,
                             position_x, position_y - 10.0, 1, 1);
            if (g_weather == WEATHER_HAIL)
                emit_info_effect(WeatherDisplayFirst + WeatherDisplayStride * WEATHER_HAIL + 5,
                                 320.0f, 120.0f, 1, 1);
        }
        if (fade_timer == 0.0) {
            if (color_alpha < 245)
                color_alpha += 10;
            else
                color_alpha = 255;
            if (sequence_time % 60 == 0)
                emit_info_effect(WeatherDisplayFirst + WeatherDisplayStride * WEATHER_HAIL + 1,
                                 position_x, position_y, 1, 2);
        } else {
            if (color_alpha <= 10) {
                --active;
                return;
            }
            color_alpha -= 10;
        }
        if (g_announced_weather != WEATHER_HAIL)
            fade_timer = 1.0f;
        if (advance_frame_and_dispatch())
            --active;
        return;
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_HAIL + 3:
        scale_x = scale_x - 0.1f;
        if (scale_x < 1.0)
            scale_x = 1.0f;
        scale_y = scale_x;
        if (fade_timer == 0.0) {
            if (color_alpha < 245)
                color_alpha += 10;
            else
                color_alpha = 255;
        } else {
            if (color_alpha > 20)
                color_alpha -= 20;
            else {
                --active;
                return;
            }
        }
        if (g_announced_weather != WEATHER_HAIL)
            fade_timer = 1.0f;
        if (advance_frame_and_dispatch())
            --active;
        return;
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_HAIL + 4:
        scale_x = scale_x - 0.1f;
        if (scale_x < 1.0)
            scale_x = 1.0f;
        scale_y = scale_x;
        if (fade_timer == 0.0) {
            if (color_alpha < 245)
                color_alpha += 10;
            else
                color_alpha = 255;
        } else {
            if (color_alpha > 20)
                color_alpha -= 20;
            else {
                --active;
                return;
            }
        }
        if (g_weather_forecast != WEATHER_HAIL)
            fade_timer = 1.0f;
        if (advance_frame_and_dispatch())
            --active;
        return;
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_HAIL + 5:
        if (fade_timer == 0.0) {
            scale_x = scale_x - 0.25;
            scale_y = scale_x;
            if (scale_x <= 1.0) {
                if (color_alpha <= 240)
                    color_alpha += 15;
                else
                    color_alpha = 255;
                scale_x = 1.0f;
                scale_y = 1.0f;
                fade_timer = 1.0f;
            }
        } else {
            fade_timer = fade_timer + 1.0;
            if (fade_timer >= 90.0) {
                scale_y = scale_y * 0.95f;
                scale_x = scale_x + 0.1f;
                if (color_alpha <= 15) {
                    --active;
                    return;
                }
                color_alpha -= 15;
            }
        }
        if (g_announced_weather == WEATHER_HAIL) {
            if (color_alpha < 245)
                color_alpha += 10;
            else
                color_alpha = 255;
        } else {
            if (color_alpha > 20)
                color_alpha -= 20;
            else {
                --active;
                return;
            }
        }
        if (advance_frame_and_dispatch())
            --active;
        return;
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_SPRING_HAZE:
        if (sequence_time == 0) {
            emit_info_effect(WeatherDisplayFirst + WeatherDisplayStride * WEATHER_SPRING_HAZE + 3,
                             position_x, position_y - 10.0, 1, 1);
            if (g_weather == WEATHER_SPRING_HAZE)
                emit_info_effect(WeatherDisplayFirst + WeatherDisplayStride * WEATHER_SPRING_HAZE +
                                     5,
                                 320.0f, 120.0f, 1, 1);
        }
        if (fade_timer == 0.0) {
            if (color_alpha < 245)
                color_alpha += 10;
            else
                color_alpha = 255;
            if (sequence_time % 60 == 0)
                emit_info_effect(WeatherDisplayFirst + WeatherDisplayStride * WEATHER_SPRING_HAZE +
                                     1,
                                 position_x, position_y, 1, 2);
        } else {
            if (color_alpha <= 10) {
                --active;
                return;
            }
            color_alpha -= 10;
        }
        if (g_announced_weather != WEATHER_SPRING_HAZE)
            fade_timer = 1.0f;
        if (advance_frame_and_dispatch())
            --active;
        return;
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_SPRING_HAZE + 3:
        scale_x = scale_x - 0.1f;
        if (scale_x < 1.0)
            scale_x = 1.0f;
        scale_y = scale_x;
        if (fade_timer == 0.0) {
            if (color_alpha < 245)
                color_alpha += 10;
            else
                color_alpha = 255;
        } else {
            if (color_alpha > 20)
                color_alpha -= 20;
            else {
                --active;
                return;
            }
        }
        if (g_announced_weather != WEATHER_SPRING_HAZE)
            fade_timer = 1.0f;
        if (advance_frame_and_dispatch())
            --active;
        return;
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_SPRING_HAZE + 4:
        scale_x = scale_x - 0.1f;
        if (scale_x < 1.0)
            scale_x = 1.0f;
        scale_y = scale_x;
        if (fade_timer == 0.0) {
            if (color_alpha < 245)
                color_alpha += 10;
            else
                color_alpha = 255;
        } else {
            if (color_alpha > 20)
                color_alpha -= 20;
            else {
                --active;
                return;
            }
        }
        if (g_weather_forecast != WEATHER_SPRING_HAZE)
            fade_timer = 1.0f;
        if (advance_frame_and_dispatch())
            --active;
        return;
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_SPRING_HAZE + 5:
        if (fade_timer == 0.0) {
            scale_x = scale_x - 0.25;
            scale_y = scale_x;
            if (scale_x <= 1.0) {
                if (color_alpha <= 240)
                    color_alpha += 15;
                else
                    color_alpha = 255;
                scale_x = 1.0f;
                scale_y = 1.0f;
                fade_timer = 1.0f;
            }
        } else {
            fade_timer = fade_timer + 1.0;
            if (fade_timer >= 90.0) {
                scale_y = scale_y * 0.95f;
                scale_x = scale_x + 0.1f;
                if (color_alpha <= 15) {
                    --active;
                    return;
                }
                color_alpha -= 15;
            }
        }
        if (g_announced_weather == WEATHER_SPRING_HAZE) {
            if (color_alpha < 245)
                color_alpha += 10;
            else
                color_alpha = 255;
        } else {
            if (color_alpha > 20)
                color_alpha -= 20;
            else {
                --active;
                return;
            }
        }
        if (advance_frame_and_dispatch())
            --active;
        return;
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_HEAVY_FOG:
        if (sequence_time == 0) {
            emit_info_effect(WeatherDisplayFirst + WeatherDisplayStride * WEATHER_HEAVY_FOG + 3,
                             position_x, position_y - 10.0, 1, 1);
            if (g_weather == WEATHER_HEAVY_FOG)
                emit_info_effect(WeatherDisplayFirst + WeatherDisplayStride * WEATHER_HEAVY_FOG + 5,
                                 320.0f, 120.0f, 1, 1);
        }
        if (fade_timer == 0.0) {
            if (color_alpha < 245)
                color_alpha += 10;
            else
                color_alpha = 255;
            if (sequence_time % 60 == 0)
                emit_info_effect(WeatherDisplayFirst + WeatherDisplayStride * WEATHER_HEAVY_FOG + 1,
                                 position_x, position_y, 1, 2);
        } else {
            if (color_alpha <= 10) {
                --active;
                return;
            }
            color_alpha -= 10;
        }
        if (g_announced_weather != WEATHER_HEAVY_FOG)
            fade_timer = 1.0f;
        if (advance_frame_and_dispatch())
            --active;
        return;
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_HEAVY_FOG + 3:
        scale_x = scale_x - 0.1f;
        if (scale_x < 1.0)
            scale_x = 1.0f;
        scale_y = scale_x;
        if (fade_timer == 0.0) {
            if (color_alpha < 245)
                color_alpha += 10;
            else
                color_alpha = 255;
        } else {
            if (color_alpha > 20)
                color_alpha -= 20;
            else {
                --active;
                return;
            }
        }
        if (g_announced_weather != WEATHER_HEAVY_FOG)
            fade_timer = 1.0f;
        if (advance_frame_and_dispatch())
            --active;
        return;
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_HEAVY_FOG + 4:
        scale_x = scale_x - 0.1f;
        if (scale_x < 1.0)
            scale_x = 1.0f;
        scale_y = scale_x;
        if (fade_timer == 0.0) {
            if (color_alpha < 245)
                color_alpha += 10;
            else
                color_alpha = 255;
        } else {
            if (color_alpha > 20)
                color_alpha -= 20;
            else {
                --active;
                return;
            }
        }
        if (g_weather_forecast != WEATHER_HEAVY_FOG)
            fade_timer = 1.0f;
        if (advance_frame_and_dispatch())
            --active;
        return;
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_HEAVY_FOG + 5:
        if (fade_timer == 0.0) {
            scale_x = scale_x - 0.25;
            scale_y = scale_x;
            if (scale_x <= 1.0) {
                if (color_alpha <= 240)
                    color_alpha += 15;
                else
                    color_alpha = 255;
                scale_x = 1.0f;
                scale_y = 1.0f;
                fade_timer = 1.0f;
            }
        } else {
            fade_timer = fade_timer + 1.0;
            if (fade_timer >= 90.0) {
                scale_y = scale_y * 0.95f;
                scale_x = scale_x + 0.1f;
                if (color_alpha <= 15) {
                    --active;
                    return;
                }
                color_alpha -= 15;
            }
        }
        if (g_announced_weather == WEATHER_HEAVY_FOG) {
            if (color_alpha < 245)
                color_alpha += 10;
            else
                color_alpha = 255;
        } else {
            if (color_alpha > 20)
                color_alpha -= 20;
            else {
                --active;
                return;
            }
        }
        if (advance_frame_and_dispatch())
            --active;
        return;
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_SNOW:
        if (sequence_time == 0) {
            emit_info_effect(WeatherDisplayFirst + WeatherDisplayStride * WEATHER_SNOW + 3,
                             position_x, position_y - 10.0, 1, 1);
            if (g_weather == WEATHER_SNOW)
                emit_info_effect(WeatherDisplayFirst + WeatherDisplayStride * WEATHER_SNOW + 5,
                                 320.0f, 120.0f, 1, 1);
        }
        if (fade_timer == 0.0) {
            if (color_alpha < 245)
                color_alpha += 10;
            else
                color_alpha = 255;
            if (sequence_time % 60 == 0)
                emit_info_effect(WeatherDisplayFirst + WeatherDisplayStride * WEATHER_SNOW + 1,
                                 position_x, position_y, 1, 2);
        } else {
            if (color_alpha <= 10) {
                --active;
                return;
            }
            color_alpha -= 10;
        }
        if (g_announced_weather != WEATHER_SNOW)
            fade_timer = 1.0f;
        if (advance_frame_and_dispatch())
            --active;
        return;
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_SNOW + 3:
        scale_x = scale_x - 0.1f;
        if (scale_x < 1.0)
            scale_x = 1.0f;
        scale_y = scale_x;
        if (fade_timer == 0.0) {
            if (color_alpha < 245)
                color_alpha += 10;
            else
                color_alpha = 255;
        } else {
            if (color_alpha > 20)
                color_alpha -= 20;
            else {
                --active;
                return;
            }
        }
        if (g_announced_weather != WEATHER_SNOW)
            fade_timer = 1.0f;
        if (advance_frame_and_dispatch())
            --active;
        return;
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_SNOW + 4:
        scale_x = scale_x - 0.1f;
        if (scale_x < 1.0)
            scale_x = 1.0f;
        scale_y = scale_x;
        if (fade_timer == 0.0) {
            if (color_alpha < 245)
                color_alpha += 10;
            else
                color_alpha = 255;
        } else {
            if (color_alpha > 20)
                color_alpha -= 20;
            else {
                --active;
                return;
            }
        }
        if (g_weather_forecast != WEATHER_SNOW)
            fade_timer = 1.0f;
        if (advance_frame_and_dispatch())
            --active;
        return;
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_SNOW + 5:
        if (fade_timer == 0.0) {
            scale_x = scale_x - 0.25;
            scale_y = scale_x;
            if (scale_x <= 1.0) {
                if (color_alpha <= 240)
                    color_alpha += 15;
                else
                    color_alpha = 255;
                scale_x = 1.0f;
                scale_y = 1.0f;
                fade_timer = 1.0f;
            }
        } else {
            fade_timer = fade_timer + 1.0;
            if (fade_timer >= 90.0) {
                scale_y = scale_y * 0.95f;
                scale_x = scale_x + 0.1f;
                if (color_alpha <= 15) {
                    --active;
                    return;
                }
                color_alpha -= 15;
            }
        }
        if (g_announced_weather == WEATHER_SNOW) {
            if (color_alpha < 245)
                color_alpha += 10;
            else
                color_alpha = 255;
        } else {
            if (color_alpha > 20)
                color_alpha -= 20;
            else {
                --active;
                return;
            }
        }
        if (advance_frame_and_dispatch())
            --active;
        return;
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_SUNSHOWER:
        if (sequence_time == 0) {
            emit_info_effect(WeatherDisplayFirst + WeatherDisplayStride * WEATHER_SUNSHOWER + 3,
                             position_x, position_y - 10.0, 1, 1);
            if (g_weather == WEATHER_SUNSHOWER)
                emit_info_effect(WeatherDisplayFirst + WeatherDisplayStride * WEATHER_SUNSHOWER + 5,
                                 320.0f, 120.0f, 1, 1);
        }
        if (fade_timer == 0.0) {
            if (color_alpha < 245)
                color_alpha += 10;
            else
                color_alpha = 255;
            if (sequence_time % 60 == 0)
                emit_info_effect(WeatherDisplayFirst + WeatherDisplayStride * WEATHER_SUNSHOWER + 1,
                                 position_x, position_y, 1, 2);
        } else {
            if (color_alpha <= 10) {
                --active;
                return;
            }
            color_alpha -= 10;
        }
        if (g_announced_weather != WEATHER_SUNSHOWER)
            fade_timer = 1.0f;
        if (advance_frame_and_dispatch())
            --active;
        return;
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_SUNSHOWER + 3:
        scale_x = scale_x - 0.1f;
        if (scale_x < 1.0)
            scale_x = 1.0f;
        scale_y = scale_x;
        if (fade_timer == 0.0) {
            if (color_alpha < 245)
                color_alpha += 10;
            else
                color_alpha = 255;
        } else {
            if (color_alpha > 20)
                color_alpha -= 20;
            else {
                --active;
                return;
            }
        }
        if (g_announced_weather != WEATHER_SUNSHOWER)
            fade_timer = 1.0f;
        if (advance_frame_and_dispatch())
            --active;
        return;
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_SUNSHOWER + 4:
        scale_x = scale_x - 0.1f;
        if (scale_x < 1.0)
            scale_x = 1.0f;
        scale_y = scale_x;
        if (fade_timer == 0.0) {
            if (color_alpha < 245)
                color_alpha += 10;
            else
                color_alpha = 255;
        } else {
            if (color_alpha > 20)
                color_alpha -= 20;
            else {
                --active;
                return;
            }
        }
        if (g_weather_forecast != WEATHER_SUNSHOWER)
            fade_timer = 1.0f;
        if (advance_frame_and_dispatch())
            --active;
        return;
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_SUNSHOWER + 5:
        if (fade_timer == 0.0) {
            scale_x = scale_x - 0.25;
            scale_y = scale_x;
            if (scale_x <= 1.0) {
                if (color_alpha <= 240)
                    color_alpha += 15;
                else
                    color_alpha = 255;
                scale_x = 1.0f;
                scale_y = 1.0f;
                fade_timer = 1.0f;
            }
        } else {
            fade_timer = fade_timer + 1.0;
            if (fade_timer >= 90.0) {
                scale_y = scale_y * 0.95f;
                scale_x = scale_x + 0.1f;
                if (color_alpha <= 15) {
                    --active;
                    return;
                }
                color_alpha -= 15;
            }
        }
        if (g_announced_weather == WEATHER_SUNSHOWER) {
            if (color_alpha < 245)
                color_alpha += 10;
            else
                color_alpha = 255;
        } else {
            if (color_alpha > 20)
                color_alpha -= 20;
            else {
                --active;
                return;
            }
        }
        if (advance_frame_and_dispatch())
            --active;
        return;
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_SPRINKLE:
        if (sequence_time == 0) {
            emit_info_effect(WeatherDisplayFirst + WeatherDisplayStride * WEATHER_SPRINKLE + 3,
                             position_x, position_y - 10.0, 1, 1);
            if (g_weather == WEATHER_SPRINKLE)
                emit_info_effect(WeatherDisplayFirst + WeatherDisplayStride * WEATHER_SPRINKLE + 5,
                                 320.0f, 120.0f, 1, 1);
        }
        if (fade_timer == 0.0) {
            if (color_alpha < 245)
                color_alpha += 10;
            else
                color_alpha = 255;
            if (sequence_time % 60 == 0)
                emit_info_effect(WeatherDisplayFirst + WeatherDisplayStride * WEATHER_SPRINKLE + 1,
                                 position_x, position_y, 1, 2);
        } else {
            if (color_alpha <= 10) {
                --active;
                return;
            }
            color_alpha -= 10;
        }
        if (g_announced_weather != WEATHER_SPRINKLE)
            fade_timer = 1.0f;
        if (advance_frame_and_dispatch())
            --active;
        return;
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_SPRINKLE + 3:
        scale_x = scale_x - 0.1f;
        if (scale_x < 1.0)
            scale_x = 1.0f;
        scale_y = scale_x;
        if (fade_timer == 0.0) {
            if (color_alpha < 245)
                color_alpha += 10;
            else
                color_alpha = 255;
        } else {
            if (color_alpha > 20)
                color_alpha -= 20;
            else {
                --active;
                return;
            }
        }
        if (g_announced_weather != WEATHER_SPRINKLE)
            fade_timer = 1.0f;
        if (advance_frame_and_dispatch())
            --active;
        return;
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_SPRINKLE + 4:
        scale_x = scale_x - 0.1f;
        if (scale_x < 1.0)
            scale_x = 1.0f;
        scale_y = scale_x;
        if (fade_timer == 0.0) {
            if (color_alpha < 245)
                color_alpha += 10;
            else
                color_alpha = 255;
        } else {
            if (color_alpha > 20)
                color_alpha -= 20;
            else {
                --active;
                return;
            }
        }
        if (g_weather_forecast != WEATHER_SPRINKLE)
            fade_timer = 1.0f;
        if (advance_frame_and_dispatch())
            --active;
        return;
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_SPRINKLE + 5:
        if (fade_timer == 0.0) {
            scale_x = scale_x - 0.25;
            scale_y = scale_x;
            if (scale_x <= 1.0) {
                if (color_alpha <= 240)
                    color_alpha += 15;
                else
                    color_alpha = 255;
                scale_x = 1.0f;
                scale_y = 1.0f;
                fade_timer = 1.0f;
            }
        } else {
            fade_timer = fade_timer + 1.0;
            if (fade_timer >= 90.0) {
                scale_y = scale_y * 0.95f;
                scale_x = scale_x + 0.1f;
                if (color_alpha <= 15) {
                    --active;
                    return;
                }
                color_alpha -= 15;
            }
        }
        if (g_announced_weather == WEATHER_SPRINKLE) {
            if (color_alpha < 245)
                color_alpha += 10;
            else
                color_alpha = 255;
        } else {
            if (color_alpha > 20)
                color_alpha -= 20;
            else {
                --active;
                return;
            }
        }
        if (advance_frame_and_dispatch())
            --active;
        return;
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_WIND_AND_RAIN:
        if (sequence_time == 0) {
            emit_info_effect(WeatherDisplayFirst + WeatherDisplayStride * WEATHER_WIND_AND_RAIN + 3,
                             position_x, position_y - 10.0, 1, 1);
            if (g_weather == WEATHER_FIRST_HIT_BOOST)
                emit_info_effect(WeatherDisplayFirst +
                                     WeatherDisplayStride * WEATHER_WIND_AND_RAIN + 5,
                                 320.0f, 120.0f, 1, 1);
        }
        if (fade_timer == 0.0) {
            if (color_alpha < 245)
                color_alpha += 10;
            else
                color_alpha = 255;
            if (sequence_time % 60 == 0)
                emit_info_effect(WeatherDisplayFirst +
                                     WeatherDisplayStride * WEATHER_WIND_AND_RAIN + 1,
                                 position_x, position_y, 1, 2);
        } else {
            if (color_alpha <= 10) {
                --active;
                return;
            }
            color_alpha -= 10;
        }
        if (g_announced_weather != WEATHER_FIRST_HIT_BOOST)
            fade_timer = 1.0f;
        if (advance_frame_and_dispatch())
            --active;
        return;
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_WIND_AND_RAIN + 3:
        scale_x = scale_x - 0.1f;
        if (scale_x < 1.0)
            scale_x = 1.0f;
        scale_y = scale_x;
        if (fade_timer == 0.0) {
            if (color_alpha < 245)
                color_alpha += 10;
            else
                color_alpha = 255;
        } else {
            if (color_alpha > 20)
                color_alpha -= 20;
            else {
                --active;
                return;
            }
        }
        if (g_announced_weather != WEATHER_FIRST_HIT_BOOST)
            fade_timer = 1.0f;
        if (advance_frame_and_dispatch())
            --active;
        return;
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_WIND_AND_RAIN + 4:
        scale_x = scale_x - 0.1f;
        if (scale_x < 1.0)
            scale_x = 1.0f;
        scale_y = scale_x;
        if (fade_timer == 0.0) {
            if (color_alpha < 245)
                color_alpha += 10;
            else
                color_alpha = 255;
        } else {
            if (color_alpha > 20)
                color_alpha -= 20;
            else {
                --active;
                return;
            }
        }
        if (g_weather_forecast != WEATHER_FIRST_HIT_BOOST)
            fade_timer = 1.0f;
        if (advance_frame_and_dispatch())
            --active;
        return;
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_WIND_AND_RAIN + 5:
        if (fade_timer == 0.0) {
            scale_x = scale_x - 0.25;
            scale_y = scale_x;
            if (scale_x <= 1.0) {
                if (color_alpha <= 240)
                    color_alpha += 15;
                else
                    color_alpha = 255;
                scale_x = 1.0f;
                scale_y = 1.0f;
                fade_timer = 1.0f;
            }
        } else {
            fade_timer = fade_timer + 1.0;
            if (fade_timer >= 90.0) {
                scale_y = scale_y * 0.95f;
                scale_x = scale_x + 0.1f;
                if (color_alpha <= 15) {
                    --active;
                    return;
                }
                color_alpha -= 15;
            }
        }
        if (g_announced_weather == WEATHER_FIRST_HIT_BOOST) {
            if (color_alpha < 245)
                color_alpha += 10;
            else
                color_alpha = 255;
        } else {
            if (color_alpha > 20)
                color_alpha -= 20;
            else {
                --active;
                return;
            }
        }
        if (advance_frame_and_dispatch())
            --active;
        return;
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_MOUNTAIN_VAPOR:
        if (sequence_time == 0) {
            emit_info_effect(WeatherDisplayFirst + WeatherDisplayStride * WEATHER_MOUNTAIN_VAPOR +
                                 3,
                             position_x, position_y - 10.0, 1, 1);
            if (g_announced_weather == WEATHER_WIND_AND_RAIN && g_weather != WEATHER_NONE &&
                get_game_mode() != GAME_MODE_STORY)
                emit_info_effect(WeatherDisplayFirst +
                                     WeatherDisplayStride * WEATHER_MOUNTAIN_VAPOR + 5,
                                 320.0f, 120.0f, 1, 1);
        }
        if (fade_timer == 0.0) {
            if (color_alpha < 245)
                color_alpha += 10;
            else
                color_alpha = 255;
            if (sequence_time % 60 == 0)
                emit_info_effect(WeatherDisplayFirst +
                                     WeatherDisplayStride * WEATHER_MOUNTAIN_VAPOR + 1,
                                 position_x, position_y, 1, 2);
        } else {
            if (color_alpha <= 10) {
                --active;
                return;
            }
            color_alpha -= 10;
        }
        if (g_announced_weather != WEATHER_WIND_AND_RAIN)
            fade_timer = 1.0f;
        if (advance_frame_and_dispatch())
            --active;
        return;
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_MOUNTAIN_VAPOR + 3:
        scale_x = scale_x - 0.1f;
        if (scale_x < 1.0)
            scale_x = 1.0f;
        scale_y = scale_x;
        if (fade_timer == 0.0) {
            if (color_alpha < 245)
                color_alpha += 10;
            else
                color_alpha = 255;
        } else {
            if (color_alpha > 20)
                color_alpha -= 20;
            else {
                --active;
                return;
            }
        }
        if (g_announced_weather != WEATHER_WIND_AND_RAIN)
            fade_timer = 1.0f;
        if (advance_frame_and_dispatch())
            --active;
        return;
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_MOUNTAIN_VAPOR + 4:
        scale_x = scale_x - 0.1f;
        if (scale_x < 1.0)
            scale_x = 1.0f;
        scale_y = scale_x;
        if (fade_timer == 0.0) {
            if (color_alpha < 245)
                color_alpha += 10;
            else
                color_alpha = 255;
        } else {
            if (color_alpha > 20)
                color_alpha -= 20;
            else {
                --active;
                return;
            }
        }
        if (g_weather_forecast != WEATHER_WIND_AND_RAIN)
            fade_timer = 1.0f;
        if (advance_frame_and_dispatch())
            --active;
        return;
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_MOUNTAIN_VAPOR + 5:
        if (fade_timer == 0.0) {
            scale_x = scale_x - 0.25;
            scale_y = scale_x;
            if (scale_x <= 1.0) {
                if (color_alpha <= 240)
                    color_alpha += 15;
                else
                    color_alpha = 255;
                scale_x = 1.0f;
                scale_y = 1.0f;
                fade_timer = 1.0f;
            }
        } else {
            fade_timer = fade_timer + 1.0;
            if (fade_timer >= 90.0) {
                scale_y = scale_y * 0.95f;
                scale_x = scale_x + 0.1f;
                if (color_alpha <= 15) {
                    --active;
                    return;
                }
                color_alpha -= 15;
            }
        }
        if (g_announced_weather == WEATHER_WIND_AND_RAIN) {
            if (color_alpha < 245)
                color_alpha += 10;
            else
                color_alpha = 255;
        } else {
            if (color_alpha > 20)
                color_alpha -= 20;
            else {
                --active;
                return;
            }
        }
        if (advance_frame_and_dispatch())
            --active;
        return;
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_RIVER_MIST:
        if (sequence_time == 0) {
            emit_info_effect(WeatherDisplayFirst + WeatherDisplayStride * WEATHER_RIVER_MIST + 3,
                             position_x, position_y - 10.0, 1, 1);
            if (g_weather == WEATHER_MOUNTAIN_VAPOR)
                emit_info_effect(WeatherDisplayFirst + WeatherDisplayStride * WEATHER_RIVER_MIST +
                                     5,
                                 320.0f, 120.0f, 1, 1);
        }
        if (fade_timer == 0.0) {
            if (color_alpha < 245)
                color_alpha += 10;
            else
                color_alpha = 255;
            if (sequence_time % 60 == 0)
                emit_info_effect(WeatherDisplayFirst + WeatherDisplayStride * WEATHER_RIVER_MIST +
                                     1,
                                 position_x, position_y, 1, 2);
        } else {
            if (color_alpha <= 10) {
                --active;
                return;
            }
            color_alpha -= 10;
        }
        if (g_announced_weather != WEATHER_MOUNTAIN_VAPOR)
            fade_timer = 1.0f;
        if (advance_frame_and_dispatch())
            --active;
        return;
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_RIVER_MIST + 3:
        scale_x = scale_x - 0.1f;
        if (scale_x < 1.0)
            scale_x = 1.0f;
        scale_y = scale_x;
        if (fade_timer == 0.0) {
            if (color_alpha < 245)
                color_alpha += 10;
            else
                color_alpha = 255;
        } else {
            if (color_alpha > 20)
                color_alpha -= 20;
            else {
                --active;
                return;
            }
        }
        if (g_announced_weather != WEATHER_MOUNTAIN_VAPOR)
            fade_timer = 1.0f;
        if (advance_frame_and_dispatch())
            --active;
        return;
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_RIVER_MIST + 4:
        scale_x = scale_x - 0.1f;
        if (scale_x < 1.0)
            scale_x = 1.0f;
        scale_y = scale_x;
        if (fade_timer == 0.0) {
            if (color_alpha < 245)
                color_alpha += 10;
            else
                color_alpha = 255;
        } else {
            if (color_alpha > 20)
                color_alpha -= 20;
            else {
                --active;
                return;
            }
        }
        if (g_weather_forecast != WEATHER_MOUNTAIN_VAPOR)
            fade_timer = 1.0f;
        if (advance_frame_and_dispatch())
            --active;
        return;
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_RIVER_MIST + 5:
        if (fade_timer == 0.0) {
            scale_x = scale_x - 0.25;
            scale_y = scale_x;
            if (scale_x <= 1.0) {
                if (color_alpha <= 240)
                    color_alpha += 15;
                else
                    color_alpha = 255;
                scale_x = 1.0f;
                scale_y = 1.0f;
                fade_timer = 1.0f;
            }
        } else {
            fade_timer = fade_timer + 1.0;
            if (fade_timer >= 90.0) {
                scale_y = scale_y * 0.95f;
                scale_x = scale_x + 0.1f;
                if (color_alpha <= 15) {
                    --active;
                    return;
                }
                color_alpha -= 15;
            }
        }
        if (g_announced_weather == WEATHER_MOUNTAIN_VAPOR) {
            if (color_alpha < 245)
                color_alpha += 10;
            else
                color_alpha = 255;
        } else {
            if (color_alpha > 20)
                color_alpha -= 20;
            else {
                --active;
                return;
            }
        }
        if (advance_frame_and_dispatch())
            --active;
        return;
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_TYPHOON:
        if (sequence_time == 0) {
            emit_info_effect(WeatherDisplayFirst + WeatherDisplayStride * WEATHER_TYPHOON + 3,
                             position_x, position_y - 10.0, 1, 1);
            if (g_weather == WEATHER_RIVER_MIST)
                emit_info_effect(WeatherDisplayFirst + WeatherDisplayStride * WEATHER_TYPHOON + 5,
                                 320.0f, 120.0f, 1, 1);
        }
        if (fade_timer == 0.0) {
            if (color_alpha < 245)
                color_alpha += 10;
            else
                color_alpha = 255;
            if (sequence_time % 60 == 0)
                emit_info_effect(WeatherDisplayFirst + WeatherDisplayStride * WEATHER_TYPHOON + 1,
                                 position_x, position_y, 1, 2);
        } else {
            if (color_alpha <= 10) {
                --active;
                return;
            }
            color_alpha -= 10;
        }
        if (g_announced_weather != WEATHER_RIVER_MIST)
            fade_timer = 1.0f;
        if (advance_frame_and_dispatch())
            --active;
        return;
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_TYPHOON + 3:
        scale_x = scale_x - 0.1f;
        if (scale_x < 1.0)
            scale_x = 1.0f;
        scale_y = scale_x;
        if (fade_timer == 0.0) {
            if (color_alpha < 245)
                color_alpha += 10;
            else
                color_alpha = 255;
        } else {
            if (color_alpha > 20)
                color_alpha -= 20;
            else {
                --active;
                return;
            }
        }
        if (g_announced_weather != WEATHER_RIVER_MIST)
            fade_timer = 1.0f;
        if (advance_frame_and_dispatch())
            --active;
        return;
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_TYPHOON + 4:
        scale_x = scale_x - 0.1f;
        if (scale_x < 1.0)
            scale_x = 1.0f;
        scale_y = scale_x;
        if (fade_timer == 0.0) {
            if (color_alpha < 245)
                color_alpha += 10;
            else
                color_alpha = 255;
        } else {
            if (color_alpha > 20)
                color_alpha -= 20;
            else {
                --active;
                return;
            }
        }
        if (g_weather_forecast != WEATHER_RIVER_MIST)
            fade_timer = 1.0f;
        if (advance_frame_and_dispatch())
            --active;
        return;
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_TYPHOON + 5:
        if (fade_timer == 0.0) {
            scale_x = scale_x - 0.25;
            scale_y = scale_x;
            if (scale_x <= 1.0) {
                if (color_alpha <= 240)
                    color_alpha += 15;
                else
                    color_alpha = 255;
                scale_x = 1.0f;
                scale_y = 1.0f;
                fade_timer = 1.0f;
            }
        } else {
            fade_timer = fade_timer + 1.0;
            if (fade_timer >= 90.0) {
                scale_y = scale_y * 0.95f;
                scale_x = scale_x + 0.1f;
                if (color_alpha <= 15) {
                    --active;
                    return;
                }
                color_alpha -= 15;
            }
        }
        if (g_announced_weather == WEATHER_RIVER_MIST) {
            if (color_alpha < 245)
                color_alpha += 10;
            else
                color_alpha = 255;
        } else {
            if (color_alpha > 20)
                color_alpha -= 20;
            else {
                --active;
                return;
            }
        }
        if (advance_frame_and_dispatch())
            --active;
        return;
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_RANDOM:
        if (sequence_time == 0) {
            emit_info_effect(WeatherDisplayFirst + WeatherDisplayStride * WEATHER_RANDOM + 3,
                             position_x, position_y - 10.0, 1, 1);
            if (g_weather == WEATHER_TYPHOON)
                emit_info_effect(WeatherDisplayFirst + WeatherDisplayStride * WEATHER_RANDOM + 5,
                                 320.0f, 120.0f, 1, 1);
        }
        if (fade_timer == 0.0) {
            if (color_alpha < 245)
                color_alpha += 10;
            else
                color_alpha = 255;
            if (sequence_time % 60 == 0)
                emit_info_effect(WeatherDisplayFirst + WeatherDisplayStride * WEATHER_RANDOM + 1,
                                 position_x, position_y, 1, 2);
        } else {
            if (color_alpha <= 10) {
                --active;
                return;
            }
            color_alpha -= 10;
        }
        if (g_announced_weather != WEATHER_TYPHOON)
            fade_timer = 1.0f;
        if (advance_frame_and_dispatch())
            --active;
        return;
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_RANDOM + 3:
        scale_x = scale_x - 0.1f;
        if (scale_x < 1.0)
            scale_x = 1.0f;
        scale_y = scale_x;
        if (fade_timer == 0.0) {
            if (color_alpha < 245)
                color_alpha += 10;
            else
                color_alpha = 255;
        } else {
            if (color_alpha > 20)
                color_alpha -= 20;
            else {
                --active;
                return;
            }
        }
        if (g_announced_weather != WEATHER_TYPHOON)
            fade_timer = 1.0f;
        if (advance_frame_and_dispatch())
            --active;
        return;
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_RANDOM + 4:
        scale_x = scale_x - 0.1f;
        if (scale_x < 1.0)
            scale_x = 1.0f;
        scale_y = scale_x;
        if (fade_timer == 0.0) {
            if (color_alpha < 245)
                color_alpha += 10;
            else
                color_alpha = 255;
        } else {
            if (color_alpha > 20)
                color_alpha -= 20;
            else {
                --active;
                return;
            }
        }
        if (g_weather_forecast != WEATHER_TYPHOON)
            fade_timer = 1.0f;
        if (advance_frame_and_dispatch())
            --active;
        return;
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_RANDOM + 5:
        if (fade_timer == 0.0) {
            scale_x = scale_x - 0.25;
            scale_y = scale_x;
            if (scale_x <= 1.0) {
                if (color_alpha <= 240)
                    color_alpha += 15;
                else
                    color_alpha = 255;
                scale_x = 1.0f;
                scale_y = 1.0f;
                fade_timer = 1.0f;
            }
        } else {
            fade_timer = fade_timer + 1.0;
            if (fade_timer >= 90.0) {
                scale_y = scale_y * 0.95f;
                scale_x = scale_x + 0.1f;
                if (color_alpha <= 15) {
                    --active;
                    return;
                }
                color_alpha -= 15;
            }
        }
        if (g_announced_weather == WEATHER_TYPHOON) {
            if (color_alpha < 245)
                color_alpha += 10;
            else
                color_alpha = 255;
        } else {
            if (color_alpha > 20)
                color_alpha -= 20;
            else {
                --active;
                return;
            }
        }
        if (advance_frame_and_dispatch())
            --active;
        return;
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_TENSHI_FINALE:
        if (sequence_time == 0) {
            emit_info_effect(WeatherDisplayFirst + WeatherDisplayStride * WEATHER_TENSHI_FINALE + 3,
                             position_x, position_y - 10.0, 1, 1);
            if (g_announced_weather == WEATHER_RANDOM && g_weather != WEATHER_NONE &&
                get_game_mode() != GAME_MODE_STORY)
                emit_info_effect(WeatherDisplayFirst +
                                     WeatherDisplayStride * WEATHER_TENSHI_FINALE + 5,
                                 320.0f, 120.0f, 1, 1);
        }
        if (fade_timer == 0.0) {
            if (color_alpha < 245)
                color_alpha += 10;
            else
                color_alpha = 255;
            if (sequence_time % 60 == 0)
                emit_info_effect(WeatherDisplayFirst +
                                     WeatherDisplayStride * WEATHER_TENSHI_FINALE + 1,
                                 position_x, position_y, 1, 2);
        } else {
            if (color_alpha <= 10) {
                --active;
                return;
            }
            color_alpha -= 10;
        }
        if (g_announced_weather != WEATHER_RANDOM)
            fade_timer = 1.0f;
        if (advance_frame_and_dispatch())
            --active;
        return;
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_TENSHI_FINALE + 3:
        scale_x = scale_x - 0.1f;
        if (scale_x < 1.0)
            scale_x = 1.0f;
        scale_y = scale_x;
        if (fade_timer == 0.0) {
            if (color_alpha < 245)
                color_alpha += 10;
            else
                color_alpha = 255;
        } else {
            if (color_alpha > 20)
                color_alpha -= 20;
            else {
                --active;
                return;
            }
        }
        if (g_announced_weather != WEATHER_RANDOM)
            fade_timer = 1.0f;
        if (advance_frame_and_dispatch())
            --active;
        return;
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_TENSHI_FINALE + 4:
        scale_x = scale_x - 0.1f;
        if (scale_x < 1.0)
            scale_x = 1.0f;
        scale_y = scale_x;
        if (fade_timer == 0.0) {
            if (color_alpha < 245)
                color_alpha += 10;
            else
                color_alpha = 255;
        } else {
            if (color_alpha > 20)
                color_alpha -= 20;
            else {
                --active;
                return;
            }
        }
        if (g_weather_forecast != WEATHER_RANDOM)
            fade_timer = 1.0f;
        if (advance_frame_and_dispatch())
            --active;
        return;
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_TENSHI_FINALE + 5:
        if (fade_timer == 0.0) {
            scale_x = scale_x - 0.25;
            scale_y = scale_x;
            if (scale_x <= 1.0) {
                if (color_alpha <= 240)
                    color_alpha += 15;
                else
                    color_alpha = 255;
                scale_x = 1.0f;
                scale_y = 1.0f;
                fade_timer = 1.0f;
            }
        } else {
            fade_timer = fade_timer + 1.0;
            if (fade_timer >= 90.0) {
                scale_y = scale_y * 0.95f;
                scale_x = scale_x + 0.1f;
                if (color_alpha <= 15) {
                    --active;
                    return;
                }
                color_alpha -= 15;
            }
        }
        if (g_announced_weather == WEATHER_RANDOM) {
            if (color_alpha < 245)
                color_alpha += 10;
            else
                color_alpha = 255;
        } else {
            if (color_alpha > 20)
                color_alpha -= 20;
            else {
                --active;
                return;
            }
        }
        if (advance_frame_and_dispatch())
            --active;
        return;
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_NONE:
        if (sequence_time == 0)
            emit_info_effect(WeatherDisplayFirst + WeatherDisplayStride * WEATHER_NONE + 3,
                             position_x, position_y - 10.0, 1, 1);
        if (g_announced_weather == WEATHER_TENSHI_FINALE) {
            if (color_alpha < 245)
                color_alpha += 10;
            else
                color_alpha = 255;
            if (sequence_time % 60 == 0)
                emit_info_effect(WeatherDisplayFirst + WeatherDisplayStride * WEATHER_NONE + 1,
                                 position_x, position_y, 1, 2);
        } else {
            if (color_alpha <= 10) {
                --active;
                return;
            }
            color_alpha -= 10;
        }
        if (advance_frame_and_dispatch())
            --active;
        return;
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_NONE + 3:
        scale_x = scale_x - 0.1f;
        if (scale_x < 1.0)
            scale_x = 1.0f;
        scale_y = scale_x;
        if (g_announced_weather == WEATHER_TENSHI_FINALE) {
            if (color_alpha < 245)
                color_alpha += 10;
            else
                color_alpha = 255;
        } else {
            if (color_alpha > 20)
                color_alpha -= 20;
            else {
                --active;
                return;
            }
        }
        if (advance_frame_and_dispatch())
            --active;
        return;
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_NONE + 4:
        scale_x = scale_x - 0.1f;
        if (scale_x < 1.0)
            scale_x = 1.0f;
        scale_y = scale_x;
        if (g_weather_forecast == WEATHER_TENSHI_FINALE) {
            if (color_alpha < 245)
                color_alpha += 10;
            else
                color_alpha = 255;
        } else {
            if (color_alpha > 20)
                color_alpha -= 20;
            else {
                --active;
                return;
            }
        }
        if (advance_frame_and_dispatch())
            --active;
        return;
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_FIRST_HIT_BOOST:
        if (sequence_time == 0) {
            emit_info_effect(WeatherDisplayFirst + WeatherDisplayStride * WEATHER_FIRST_HIT_BOOST +
                                 3,
                             position_x, position_y - 10.0, 1, 1);
            --active;
            return;
        }
        if (advance_frame_and_dispatch())
            --active;
        return;
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_FIRST_HIT_BOOST + 3:
        if (g_announced_weather == WEATHER_NONE && g_weather_forecast == WEATHER_NONE) {
            if (color_alpha < 240)
                color_alpha += 15;
            else
                color_alpha = 255;
        } else {
            if (color_alpha > 20)
                color_alpha -= 20;
            else {
                --active;
                return;
            }
        }
        if (advance_frame_and_dispatch())
            --active;
        return;
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_FIRST_HIT_BOOST + 4:
        scale_x = scale_x - 0.1f;
        if (scale_x < 1.0)
            scale_x = 1.0f;
        scale_y = scale_x;
        if (g_weather_forecast == WEATHER_NONE) {
            if (color_alpha < 245)
                color_alpha += 10;
            else
                color_alpha = 255;
        } else {
            if (color_alpha > 20)
                color_alpha -= 20;
            else {
                --active;
                return;
            }
        }
        if (advance_frame_and_dispatch())
            --active;
        return;
    case 900:
    case 901:
    case 902:
    case 903:
    case 904:
    case 905:
    case 906:
    case 907:
    case 908:
    case 909:
    case 910:
    case 911:
    case 912:
    case 913:
    case 914:
    case 915:
    case 916:
    case 917:
    case 918:
    case 919:
    case 920:
    case 921:
    case 922:
        fade_late_info_effect(frame_timer, color_alpha, active);
        if (frame_timer < 30) {
            const float angle = frame_timer * 3.0;
            position_x = (1.0 - lookup_orientation_sine_quantized_abs(angle)) * 480.0 + 640.0;
        }
        if (advance_frame_and_dispatch())
            --active;
        return;
    default:
        return;
    }
}
