#pragma once
#include <math.h>
#include "engine/BattleMath.hpp"
#include <stddef.h>
#include "battle/spell/SpellRuntime.hpp"
#include "battle/fighter/PostSequenceTransition.hpp"
#include <deque>
#include "characters/AnimationSequenceVirtuals.hpp"
namespace th105 {
#define ENTRY(seq) (sequence_time==0 && frame_timer==0 && frame_index==0 && sequence_index==(seq))

struct InfoManager;
extern InfoManager *g_info_manager;
extern int g_battle_difficulty;
extern int g_weather;
extern short g_weather_timer;
extern unsigned char g_battle_stage;
struct TenshiEvent130 {
    void trigger(int);
    void *pair(float,float);
    void music(int,int);
    void pair_mode(int,unsigned char);
};
struct TenshiActionScratch { void reset(); };
// Pointer-only receiver view, not a recovered complete Character allocation.
// Declaration-only helpers describe this caller; no callee implementation credit.


}

namespace th105 {  }
