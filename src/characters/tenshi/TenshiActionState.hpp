#pragma once
#include <math.h>
#include <stddef.h>
#include "battle/spell/SpellRuntime.hpp"
#include "battle/fighter/PostSequenceTransition.hpp"
#include <deque>
#include "characters/AnimationSequenceVirtuals.hpp"
namespace th105 {
#define ENTRY(seq) (sequence_time==0 && frame_timer==0 && frame_index==0 && sequence_index==(seq))

struct InfoManager;
extern InfoManager *g_info_manager;
unsigned __cdecl tenshi_random(int);
unsigned __cdecl tenshi_random_u32();
float __cdecl tenshi_atan(float,float);
float __cdecl tenshi_sine(float);
float __cdecl tenshi_cosine(float);
float __cdecl tenshi_square(float);
void __cdecl tenshi_bgm_volume(int,int);
void __cdecl tenshi_fade_in(unsigned,int);
void __cdecl tenshi_fade_out(unsigned,int);
void __cdecl tenshi_play_bgm(const char *);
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
