#include <math.h>
#include "engine/AbsoluteScalarFloat.hpp"

namespace th105 {

float __cdecl absolute_scalar_float(float value)
{
    __declspec(align(64)) const float aligned_value = value;
    return fabsf(aligned_value);
}

} // namespace th105
