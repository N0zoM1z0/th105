#include <stddef.h>
#include "battle/scenario/ScenarioData.hpp"
#include "battle/collision/Collision.hpp"
namespace th105 {
typedef char AccumulatedOffset[offsetof(Character, accumulated_counter_488) == 0x488 ? 1 : -1];
typedef char PendingOffset[offsetof(Character, pending_time_stop) == 0x48a ? 1 : -1];
void Character::set_pending_gate_48a(short value) {pending_time_stop=value;}
void ScenarioResultResource::start() {active=1;}
}
