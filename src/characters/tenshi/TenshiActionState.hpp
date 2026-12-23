#pragma once
#include <math.h>
#include "engine/BattleMath.hpp"
#include <stddef.h>
#include "battle/spell/SpellRuntime.hpp"
#include "battle/info/InfoManager.hpp"
#include <deque>
#include "characters/AnimationSequenceVirtuals.hpp"
#include "battle/BattleState.hpp"
namespace th105 {
#define ENTRY(seq) (sequence_time==0 && frame_timer==0 && frame_index==0 && sequence_index==(seq))

struct InfoManager;

}

