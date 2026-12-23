#pragma once

namespace th105 {
class Character;

bool __fastcall is_in_basic_movement_range(Character *fighter);
void __fastcall update_air_recovery(Character *fighter);
} // namespace th105
