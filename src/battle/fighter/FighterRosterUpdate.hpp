#pragma once

namespace th105 {
struct FighterRoster;

void __fastcall commit_fighter_physics_status_timers(FighterRoster *context);
void __fastcall update_shared_states(FighterRoster *context);
} // namespace th105
