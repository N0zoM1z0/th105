#include "AngleTangent.hpp"
#include "engine/AngleLookup.hpp"
#include "engine/AngleTangent.hpp"

// Strict single-precision rounding without exception-sensitive scheduling.
#pragma float_control(except, off, push)

namespace th105 {

float __cdecl lookup_orientation_tangent(float phase)
{
    float cosine = lookup_orientation_cosine_quantized_abs(phase);
    if (cosine == 0.0f)
        return 0.0f;
    return lookup_orientation_sine_quantized_abs(phase) / cosine;
}

} // namespace th105

#pragma float_control(pop)
