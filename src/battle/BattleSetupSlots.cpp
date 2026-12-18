#include "BattleController.hpp"
#include "GameMode.hpp"

#include <deque>
#include <vector>

namespace th105 {

extern "C" void __cdecl _invalid_parameter_noinfo();

typedef std::deque<short> SidePayloadView;

struct FixedBattleSetupSlotView {
    unsigned char side_value_lo[2];
    unsigned char side_byte_05[2];
    unsigned char side_byte_06[2];
    unsigned char side_byte_04[2];
    SidePayloadView payload[2];
    unsigned char token_tag[2];
    unsigned char tail_32;
    unsigned char tail_33;
    unsigned char tail_34;
    unsigned char padding_35[3];
    unsigned tail_dword;
};

struct FixedSlotEnvelopeView {
    FixedBattleSetupSlotView setup_00;
    SidePayloadView private_payload;
};

typedef std::vector<FixedSlotEnvelopeView> FixedSlotVectorView;
typedef char FixedSlotVectorView_size_must_be_0x10[
    sizeof(FixedSlotVectorView) == 0x10 ? 1 : -1];

struct SetupTokenInput {
    unsigned value_00;
    unsigned char tag_04;
    unsigned char padding_05[3];
};

struct MatchSetupSideView {
    int value_00;
    unsigned char byte_04;
    unsigned char byte_05;
    unsigned char byte_06;
    unsigned char padding_07;
    SidePayloadView payload;
    SetupTokenInput *token_1c;
};

struct MatchSetupView {
    int terminal_00;
    unsigned char terminal_04;
    unsigned char terminal_05;
    unsigned char padding_06[2];
    MatchSetupSideView sides[2];
    unsigned terminal_dword;
};

struct FixedSlotStoreView {
    unsigned allocator;
    FixedSlotEnvelopeView *begin;
    FixedSlotEnvelopeView *end;
    unsigned capacity;

    FixedBattleSetupSlotView *select_slot_4275e0(int slot);
};

struct SavedTokenMetadata {
    unsigned value_00;
    unsigned char tag_04;
    unsigned char padding_05[3];
};

struct BattleInputGateSetupView {
    unsigned retained_token_values[2];
    unsigned char padding_08[0x60];
    unsigned short sequence;
    unsigned char padding_6a[2];
    unsigned char sequence_ready;
    unsigned char padding_6d[0x63];
    unsigned short frame;
    unsigned char padding_d2[2];
    unsigned char frame_ready;
    unsigned char padding_d5[3];
    SavedTokenMetadata saved_tokens[2];
    unsigned char padding_e8[8];
    signed char saved_token_mask;
    unsigned char padding_f1[3];
    FixedSlotStoreView slots_f4;
    FixedBattleSetupSlotView *selected_slot;
    unsigned char padding_108[0x38];
    signed char maximum_saved_slot;
    signed char loaded_slot;
};

typedef char MatchSetupSideView_size_must_be_0x20[
    sizeof(MatchSetupSideView) == 0x20 ? 1 : -1];
typedef char MatchSetupView_size_must_be_0x4c[
    sizeof(MatchSetupView) == 0x4c ? 1 : -1];
typedef char WatchSequenceReadyOffset[
    offsetof(BattleInputGateSetupView, sequence_ready) == 0x6c ? 1 : -1];
typedef char WatchFrameOffset[
    offsetof(BattleInputGateSetupView, frame) == 0xd0 ? 1 : -1];
typedef char WatchFrameReadyOffset[
    offsetof(BattleInputGateSetupView, frame_ready) == 0xd4 ? 1 : -1];
typedef char WatchMetadataOffset[
    offsetof(BattleInputGateSetupView, saved_tokens) == 0xd8 ? 1 : -1];

typedef char BattleInputGateSetupView_loaded_slot_offset_must_be_0x141[
    offsetof(BattleInputGateSetupView, loaded_slot) == 0x141 ? 1 : -1];

FixedBattleSetupSlotView *FixedSlotStoreView::select_slot_4275e0(int slot)
{
    if (begin == 0 ||
        static_cast<unsigned>(slot) >=
            static_cast<unsigned>(end - begin)) {
        _invalid_parameter_noinfo();
    }
    return &begin[slot].setup_00;
}

void BattleInputGate::save_battle_setup_slot(
    signed char slot,
    MatchSetup *setup)
{
    if (slot < 0) {
        return;
    }

    BattleInputGateSetupView *owner =
        reinterpret_cast<BattleInputGateSetupView *>(this);
    FixedSlotVectorView *slots =
        reinterpret_cast<FixedSlotVectorView *>(&owner->slots_f4);
    if (slot > static_cast<signed char>(slots->size())) {
        return;
    }

    owner->selected_slot = owner->slots_f4.select_slot_4275e0(slot);
    int side = 0;
    int payload_offset = 0;
    const unsigned char *source =
        reinterpret_cast<const unsigned char *>(setup) + 0x0d;
    for (; payload_offset < 0x28;
         payload_offset += 0x14, ++side, source += 0x20) {
        reinterpret_cast<unsigned char *>(owner->selected_slot)[side] =
            source[-5];
        reinterpret_cast<unsigned char *>(owner->selected_slot)[side + 2] =
            source[0];
        *reinterpret_cast<SidePayloadView *>(
            reinterpret_cast<unsigned char *>(owner->selected_slot) +
            payload_offset + 8) =
            *reinterpret_cast<const SidePayloadView *>(source + 3);
        reinterpret_cast<unsigned char *>(owner->selected_slot)[side + 6] =
            source[-1];
        reinterpret_cast<unsigned char *>(owner->selected_slot)[side + 4] =
            source[1];
        if (*reinterpret_cast<SetupTokenInput *const *>(source + 0x17) != 0) {
            reinterpret_cast<unsigned char *>(owner->selected_slot)
                [side + 0x30] =
                (*reinterpret_cast<SetupTokenInput *const *>(source + 0x17))
                    ->tag_04;
            owner->retained_token_values[side] =
                (*reinterpret_cast<SetupTokenInput *const *>(source + 0x17))
                    ->value_00;
        } else {
            owner->retained_token_values[side] = 0;
        }
    }

    owner->selected_slot->tail_32 =
        *reinterpret_cast<const unsigned char *>(setup);
    owner->selected_slot->tail_33 =
        *(reinterpret_cast<const unsigned char *>(setup) + 4);
    owner->selected_slot->tail_34 =
        *(reinterpret_cast<const unsigned char *>(setup) + 5);
    owner->selected_slot->tail_dword =
        *reinterpret_cast<const unsigned *>(
            reinterpret_cast<const unsigned char *>(setup) + 0x48);
    owner->maximum_saved_slot =
        slot > owner->maximum_saved_slot
            ? slot
            : owner->maximum_saved_slot;
}

void BattleInputGate::load_battle_setup_slot(
    signed char slot,
    MatchSetup *setup)
{
    if (slot < 0) {
        return;
    }

    BattleInputGateSetupView *owner =
        reinterpret_cast<BattleInputGateSetupView *>(this);
    FixedSlotStoreView *slots = &owner->slots_f4;
    FixedSlotVectorView *slot_vector =
        reinterpret_cast<FixedSlotVectorView *>(slots);
    if (slot > static_cast<signed char>(slot_vector->size())) {
        return;
    }

    FixedBattleSetupSlotView *selected = owner->slots_f4.select_slot_4275e0(slot);
    owner->loaded_slot = slot;
    owner->selected_slot = selected;
    MatchSetupView *config = reinterpret_cast<MatchSetupView *>(setup);
    for (int side = 0; side < 2; ++side) {
        config->sides[side].value_00 =
            static_cast<signed char>(owner->selected_slot->side_value_lo[side]);
        config->sides[side].byte_05 =
            owner->selected_slot->side_byte_05[side];
        config->sides[side].payload =
            owner->selected_slot->payload[side];
        config->sides[side].byte_04 =
            owner->selected_slot->side_byte_04[side];
        config->sides[side].byte_06 =
            owner->selected_slot->side_byte_06[side];
        if ((owner->saved_token_mask & (1 << side)) != 0) {
            owner->saved_tokens[side].tag_04 =
                owner->selected_slot->token_tag[side];
            config->sides[side].token_1c =
                ((owner->saved_token_mask & (1 << side)) != 0)
                    ? reinterpret_cast<SetupTokenInput *>(&owner->saved_tokens[side])
                    : 0;
        } else {
            config->sides[side].token_1c = 0;
        }
    }

    config->terminal_00 = static_cast<signed char>(
        owner->selected_slot->tail_32);
    config->terminal_04 = owner->selected_slot->tail_33;
    config->terminal_05 = owner->selected_slot->tail_34;
    config->terminal_dword = owner->selected_slot->tail_dword;
}

static inline void rebind_saved_token(
    SetupTokenInput *&token, unsigned char &tag, SavedTokenMetadata *saved,
    const SetupTokenInput *source)
{
    if (token != 0) {
        tag = source->tag_04;
        token = reinterpret_cast<SetupTokenInput *>(saved);
    } else {
        token = 0;
    }
}

void BattleInputGate::configure_watch_player_42bc40(
    signed char slot, MatchSetup *setup)
{
    BattleInputGateSetupView *owner =
        reinterpret_cast<BattleInputGateSetupView *>(this);
    MatchSetupView *config = reinterpret_cast<MatchSetupView *>(setup);
    owner->saved_token_mask = static_cast<signed char>(
        2 * (config->sides[1].token_1c != 0) +
        (config->sides[0].token_1c != 0));
    save_battle_setup_slot(slot, setup);
    owner->sequence_ready = 1;
    owner->sequence = 0;
    rebind_saved_token(config->sides[0].token_1c, owner->saved_tokens[0].tag_04,
        &owner->saved_tokens[0], config->sides[0].token_1c);
    owner->frame_ready = 1;
    owner->frame = 0;
    // The second side copies its tag from the already rebound first-side token.
    rebind_saved_token(config->sides[1].token_1c, owner->saved_tokens[1].tag_04,
        &owner->saved_tokens[1], config->sides[0].token_1c);
}

} // namespace th105
