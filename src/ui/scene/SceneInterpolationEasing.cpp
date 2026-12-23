#include "ui/scene/SceneTimelinePlayer.hpp"
#include "engine/AngleLookup.hpp"
namespace th105 {

float SceneTimelinePlayer::apply_easing(int mode, float value)
{
    if (value <= 0.0f)
        return 0.0f;
    if (value >= 1.0f)
        return 1.0f;
    switch (mode) {
    case EasingLinear:
        return value;
    case EasingSineIn: {
        float angle = value * 90.0;
        return 1.0f - lookup_orientation_cosine_quantized_abs(angle);
    }
    case EasingSineOut: {
        float angle = value * 90.0;
        return lookup_orientation_sine_quantized_abs(angle);
    }
    default:
        return 1.0f;
    }
}

} // namespace th105
