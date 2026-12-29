#pragma once

namespace th105 {

// Float atan2 under strict floating point (0x00406540). Callers may still
// need double arithmetic before a later float store.

float __cdecl atan2_degrees(float y, float x);
} // namespace th105
