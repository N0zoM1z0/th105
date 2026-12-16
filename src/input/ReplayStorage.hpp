#pragma once

#include "engine/CriticalSectionWrapper.hpp"
#include "input/InputManager.hpp"
#include <stddef.h>
#include <deque>
#include <string>
#include <vector>

namespace th105 {

struct ReplayStorageSlot {
    unsigned char side_fields_00[8];
    std::deque<short> side_payloads_08[2];
    unsigned char tags_30[5];
    unsigned tail_38;
    std::deque<short> private_payload_3c;
};

struct ReplayStorageLifetime {
    CInputManager *input_00;
    CInputManager *input_04;
    CInputManagerEx injected_08[2];
    CInputManager *selected_0d8;
    unsigned unknown_0dc;
    CInputManager *selected_0e0;
    unsigned unknown_0e4;
    unsigned char header_0e8[4];
    unsigned char title_flag_0ec;
    unsigned char header_0ed[5];
    std::vector<ReplayStorageSlot> slots_0f4;
    ReplayStorageSlot *selected_slot_104;
    std::string filename_108;
    CriticalSectionWrapper lock_124;
    unsigned char field_140;
    unsigned char field_141;

    ReplayStorageLifetime();
};

extern ReplayStorageLifetime g_replay_storage_lifetime;

typedef char ReplaySlotSize[sizeof(ReplayStorageSlot) == 0x50 ? 1 : -1];
typedef char ReplayStorageInputs[offsetof(ReplayStorageLifetime, injected_08) == 8 ? 1 : -1];
typedef char ReplayStorageTitleFlag[offsetof(ReplayStorageLifetime, title_flag_0ec) == 0xec ? 1 : -1];
typedef char ReplayStorageSlots[offsetof(ReplayStorageLifetime, slots_0f4) == 0xf4 ? 1 : -1];
typedef char ReplayStorageLock[offsetof(ReplayStorageLifetime, lock_124) == 0x124 ? 1 : -1];
typedef char ReplayStorageTail[offsetof(ReplayStorageLifetime, field_141) == 0x141 ? 1 : -1];

} // namespace th105
