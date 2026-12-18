#include "ScenarioCommandUpdate.cpp"

// Keep the activity query outlined. The character query must stay external
// so VC8 does not move the wave-index load across it.
#pragma auto_inline(off)
#include "battle/BattleSlotActivity.cpp"
#pragma auto_inline(on)
