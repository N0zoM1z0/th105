#pragma once

#include "battle/effects/EffectManager.hpp"
#include <stddef.h>

namespace th105 {

// Shared practice/CPU settings allocated by the 0x00438F50 bootstrap.
struct PairInputState {
    unsigned char enabled;
    int value_04;
    int value_08;
    int value_0c;
    int value_10;
    int value_14;
    int value_18;
    int value_1c;
    int value_20;
    int value_24;
    int value_28;
    unsigned char flag_2c;
    unsigned char unknown_2d;
    unsigned char flag_2e;

    void reset();
};

typedef char PairInputStateSize[sizeof(PairInputState) == 0x30 ? 1 : -1];
typedef char PairInputStateFlags[offsetof(PairInputState, flag_2c) == 0x2c ? 1 : -1];

extern PairInputState *g_pair_input_state;
extern CEffectManager<EffectObject> *g_battle_effect_pool;
extern std::map<unsigned int, unsigned short> g_info_effect_lookup_map;

void initialize_shared_battle_runtime();
void destroy_shared_battle_runtime();

} // namespace th105
