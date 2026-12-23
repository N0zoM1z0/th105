#pragma once

namespace th105 {
struct FighterPhaseContext;

void __fastcall commit_fighter_physics_status_timers(FighterPhaseContext *context);
void __fastcall run_active_character_and_owned_object_callbacks(FighterPhaseContext *context);
} // namespace th105
