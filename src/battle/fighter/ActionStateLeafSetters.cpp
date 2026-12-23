#include <stddef.h>
#include "battle/scenario/ScenarioData.hpp"
#include "battle/collision/Collision.hpp"
namespace th105 {
typedef char PendingOffset[offsetof(Character, pending_time_stop) == 0x48a ? 1 : -1];
void Character::request_time_stop(short frames)
{
    pending_time_stop = frames;
}
void ScenarioResultResource::start()
{
    active = 1;
}
}
