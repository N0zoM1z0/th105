#pragma once

namespace th105 {
struct MatchSetup;

void __cdecl apply_story_match_setup(MatchSetup *setup);
void __cdecl initialize_story_managers();
void __cdecl initialize_story_slot_two();
void __cdecl reset_story_loading_runtime();
} // namespace th105
