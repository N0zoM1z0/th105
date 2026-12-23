#include "battle/WeatherIds.hpp"
#include "battle/effects/EffectIds.hpp"
#include "audio/IndexedSoundEvents.hpp"
#include "battle/animation/AnimationSpriteState.hpp"
#include "battle/info/InfoManager.hpp"
#include "battle/effects/EffectObjectHierarchy.hpp"
#include <stddef.h>
#include "engine/AngleLookup.hpp"

using namespace th105;

void InfoEffectObject::prepare_render_transform()
{
    AnimationObject::prepare_render_transform();
    float shift = (1.0 - lookup_orientation_cosine(3 * g_info_manager->slide_progress)) * 200.0 *
                  slide_factor;
    sprite.translate(0.0f, shift, 0.0f);
}
void InfoEffectObject::initialize_effect_action()
{
    if (current_action >= FirstBgmBannerAction)
        slide_factor = 0.0f;
    else if (current_action >= WeatherDisplayFirst)
        slide_factor = -1.0f;
    else if (current_action < CardAuraLarge && current_action >= FirstRoundIntro)
        slide_factor = 0.0f;
    else
        slide_factor = 1.0f;
    screen_space = 1;
    switch (current_action) {
    case FirstRoundIntro:
    case SecondRoundIntro:
    case FinalRoundIntro:
    case StoryRoundIntro:
        scale_y = scale_x = 2.0f;
        break;
    case RoundStartCue:
    case RoundKnockoutBanner:
    case MatchKnockoutBanner:
    case StoryKnockoutBanner:
        scale_y = scale_x = 0.5f;
        break;
    case RoundNumberBanner:
        color_alpha = 128;
        break;
    case KnockoutBurst:
        dispatch_indexed_event_member(SystemSoundKnockoutBurst);
        break;
    case FirstCardReadyGlow:
        center_x = 20.0f;
        center_y = -33.0f;
        break;
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_SUNNY:
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_DRIZZLE:
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_CLOUDY:
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_BLUE_SKY:
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_HAIL:
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_SPRING_HAZE:
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_HEAVY_FOG:
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_SNOW:
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_SUNSHOWER:
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_SPRINKLE:
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_WIND_AND_RAIN:
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_MOUNTAIN_VAPOR:
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_RIVER_MIST:
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_TYPHOON:
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_RANDOM:
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_TENSHI_FINALE:
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_NONE:
        color_alpha = 0;
        fade_timer = 0.0f;
        break;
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
        color_alpha = 0;
        fade_timer = 0.0f;
        break;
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
        fade_timer = 0.0f;
        break;
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_SUNNY + 3:
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_DRIZZLE + 3:
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_CLOUDY + 3:
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_BLUE_SKY + 3:
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_HAIL + 3:
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_SPRING_HAZE + 3:
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_HEAVY_FOG + 3:
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_SNOW + 3:
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_SUNSHOWER + 3:
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_SPRINKLE + 3:
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_WIND_AND_RAIN + 3:
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_MOUNTAIN_VAPOR + 3:
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_RIVER_MIST + 3:
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_TYPHOON + 3:
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_RANDOM + 3:
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_TENSHI_FINALE + 3:
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_NONE + 3:
        scale_y = scale_x = 4.0f;
        color_alpha = 0;
        fade_timer = 0.0f;
        break;
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_SUNNY + 4:
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_DRIZZLE + 4:
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_CLOUDY + 4:
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_BLUE_SKY + 4:
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_HAIL + 4:
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_SPRING_HAZE + 4:
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_HEAVY_FOG + 4:
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_SNOW + 4:
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_SUNSHOWER + 4:
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_SPRINKLE + 4:
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_WIND_AND_RAIN + 4:
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_MOUNTAIN_VAPOR + 4:
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_RIVER_MIST + 4:
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_TYPHOON + 4:
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_RANDOM + 4:
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_TENSHI_FINALE + 4:
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_NONE + 4:
        scale_y = scale_x = 4.0f;
        color_alpha = 0;
        fade_timer = 0.0f;
        break;
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_SUNNY + 5:
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_DRIZZLE + 5:
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_CLOUDY + 5:
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_BLUE_SKY + 5:
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_HAIL + 5:
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_SPRING_HAZE + 5:
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_HEAVY_FOG + 5:
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_SNOW + 5:
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_SUNSHOWER + 5:
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_SPRINKLE + 5:
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_WIND_AND_RAIN + 5:
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_MOUNTAIN_VAPOR + 5:
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_RIVER_MIST + 5:
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_TYPHOON + 5:
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_RANDOM + 5:
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_TENSHI_FINALE + 5:
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_NONE + 5:
        fade_timer = 0.0f;
        color_alpha = 0;
        scale_y = scale_x = 5.0f;
        break;
    case CardAuraLarge:
    case CardAuraSmall:
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_FIRST_HIT_BOOST:
    case WeatherDisplayFirst + WeatherDisplayStride *WEATHER_FIRST_HIT_BOOST + 3:
        color_alpha = 0;
        break;
    default:
        break;
    }
}
