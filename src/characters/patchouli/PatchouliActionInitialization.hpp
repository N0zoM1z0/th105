#pragma once

#include <stddef.h>
class AnimationObject;
namespace th105 {
class Character;
// Pointer-only receiver/returned-record views; no complete owner is instantiated.

float __fastcall stage_surface_height_at_x(::AnimationObject *object);
}
