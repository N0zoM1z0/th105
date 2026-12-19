#pragma once

#include <deque>

namespace th105 {

class Character;
struct FileReader;
struct std::string;

typedef std::deque<short> SidePayload;

struct FixedBattleSetupSlot {
    unsigned char side_value_lo[2];
    unsigned char side_byte_05[2];
    unsigned char side_byte_06[2];
    unsigned char side_byte_04[2];
    SidePayload payload[2];
    unsigned char token_tag[2];
    unsigned char tail_32;
    unsigned char tail_33;
    unsigned char tail_34;
    unsigned char padding_35[3];
    unsigned tail_dword;
};

struct FixedSlotEnvelope {
    FixedBattleSetupSlot setup_00;
    SidePayload private_payload;

    bool deserialize_fixed_slot_envelope(FileReader *reader);
};

struct FixedSlotEnvelopeVector {
    unsigned allocator;
    FixedSlotEnvelope *begin;
    FixedSlotEnvelope *end;
    FixedSlotEnvelope *capacity_end;
};

typedef char SidePayload_size_must_be_0x14[
    sizeof(SidePayload) == 0x14 ? 1 : -1];
typedef char FixedBattleSetupSlot_size_must_be_0x3c[
    sizeof(FixedBattleSetupSlot) == 0x3c ? 1 : -1];
typedef char FixedSlotEnvelope_size_must_be_0x50[
    sizeof(FixedSlotEnvelope) == 0x50 ? 1 : -1];
typedef char FixedSlotEnvelopeVector_size_must_be_0x10[
    sizeof(FixedSlotEnvelopeVector) == 0x10 ? 1 : -1];

// One-hop contracts reached directly from the BattleController island. These
// names are neutral reconstruction views; no original class ownership is
// claimed beyond the observed __thiscall receiver.

struct BattleSetupOwner {
    void save_battle_setup_slot(signed char slot, const void *setup);
    void load_battle_setup_slot(signed char slot, void *setup);
    void configure_session_input_slots(
        signed char slot_count,
        signed char game_mode);
    bool load_battle_input_recording(const char *path);
};

unsigned int __thiscall update_fighter_scripted_input_state(Character *fighter);

} // namespace th105
