#pragma once

#include "engine/CriticalSectionWrapper.hpp"
#include "input/InputManager.hpp"
#include <stddef.h>
#include <deque>
#include <string>
#include <vector>

namespace th105 {

struct ReplayStorageSlot {
    unsigned char side_fields[8];
    std::deque<short> side_payloads[2];
    unsigned char tags[5];
    unsigned tail_38;
    std::deque<short> private_payload;
};

struct ReplayStorageLifetime {
    CInputManager *input_00;
    CInputManager *input_04;
    CInputManagerEx injected[2];
    CInputManager *selected_0d8;
    unsigned unknown_0dc;
    CInputManager *selected_0e0;
    unsigned unknown_0e4;
    unsigned char header_0e8[4];
    unsigned char title_flag;
    unsigned char header_0ed[5];
    std::vector<ReplayStorageSlot> slots;
    ReplayStorageSlot *selected_slot;
    std::string filename;
    CriticalSectionWrapper lock_124;
    unsigned char field_140;
    unsigned char field_141;

    ReplayStorageLifetime();
};

extern ReplayStorageLifetime g_replay_storage_lifetime;

typedef char ReplaySlotSize[sizeof(ReplayStorageSlot) == 0x50 ? 1 : -1];
typedef char ReplayStorageInputs[offsetof(ReplayStorageLifetime, injected) == 8 ? 1 : -1];
typedef char ReplayStorageTitleFlag[offsetof(ReplayStorageLifetime, title_flag) == 0xec ? 1 : -1];
typedef char ReplayStorageSlots[offsetof(ReplayStorageLifetime, slots) == 0xf4 ? 1 : -1];
typedef char ReplayStorageLock[offsetof(ReplayStorageLifetime, lock_124) == 0x124 ? 1 : -1];
typedef char ReplayStorageTail[offsetof(ReplayStorageLifetime, field_141) == 0x141 ? 1 : -1];

} // namespace th105
