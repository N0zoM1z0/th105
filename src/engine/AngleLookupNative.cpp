// Preserve strict float rounding without propagating the aligned frame to CIL callers.
#pragma float_control(precise, on)
#pragma fenv_access(on)
#include "AngleLookup.cpp"
