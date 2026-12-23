#pragma once

namespace th105 {
class Character;

void __fastcall decrement_fighter_timers_and_cleanup(Character *fighter);
void __fastcall process_fighter_transient_status(Character *fighter);
} // namespace th105
