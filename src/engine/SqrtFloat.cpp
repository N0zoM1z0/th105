#include <math.h>
#include "engine/SqrtFloat.hpp"

namespace th105 {

float __cdecl sqrt_float_value(float value)
{
    return sqrt(static_cast<double>(value));
}

} // namespace th105
