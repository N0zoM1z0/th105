#pragma once

class AnimationObject;
namespace th105 {
class Character;

bool __fastcall has_expired_air_hitstun(Character *fighter);
bool __fastcall is_in_guard_or_recovery_range(Character *fighter);
bool __fastcall is_in_hit_reaction(Character *fighter);
bool __fastcall is_y_at_or_below_stage_surface(::AnimationObject *object);
} // namespace th105
