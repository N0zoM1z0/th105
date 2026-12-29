#include "ScenarioCommandUpdate.cpp"

// The activity query stays out of line; the wave index must not be loaded
// before the character query.
#pragma auto_inline(off)
#include "battle/BattleSlotActivity.cpp"
#pragma auto_inline(on)
