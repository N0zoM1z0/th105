#include "SceneInterpolationRuntime.hpp"
namespace th105 {

float __cdecl lookup_orientation_sine_quantized_abs(float phase);
float __cdecl lookup_orientation_cosine_quantized_abs(float phase);

float SceneRenderCluster::apply_easing(int mode, float value)
{
    if (value <= 0.0f)
        return 0.0f;
    if (value >= 1.0f)
        return 1.0f;
    switch (mode) {
    case 0:
        return value;
    case 1: {
        float angle = static_cast<float>(static_cast<double>(value) * 90.0);
        return static_cast<float>(1.0f - lookup_orientation_cosine_quantized_abs(angle));
    }
    case 2: {
        float angle = static_cast<float>(static_cast<double>(value) * 90.0);
        return lookup_orientation_sine_quantized_abs(angle);
    }
    default:
        return 1.0f;
    }
}

} // namespace th105
