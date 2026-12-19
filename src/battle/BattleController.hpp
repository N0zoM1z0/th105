#pragma once

#include "ui/select/UiSelectionState.hpp"

#include "engine/CriticalSectionWrapper.hpp"
#include "battle/spell/SpellData.hpp"
#include "battle/effects/BattleEnvironment.hpp"

namespace th105 {

class Character;
struct PostSequenceContextView;
struct MatchSetup;
struct BattleInputGate;
struct BattleController;

struct SceneExitTransition {
    unsigned char storage_00[0x78];

    explicit SceneExitTransition(BattleController *controller);
};

bool __cdecl is_menu_initial_press(
    int index,
    int unused_1,
    int unused_2,
    int unused_3);
unsigned __cdecl get_session_setup_option();
BattleInputGate *__cdecl get_player2_input();
void __cdecl dispatch_indexed_event(unsigned index);
void __cdecl install_menu_object(void *object);

struct SynchronizedInputState {
    unsigned char unknown_00[0x3c];
    ShortDeque8 controls;

    unsigned char is_input_available();
    unsigned short pop_control_word(unsigned short *output);
};

struct FighterControlInput {
    unsigned char unknown_00[0x62];
    unsigned short control_low_bits;
};

struct BattleInputGate {
    FighterControlInput *first_control_input;
    FighterControlInput *second_control_input;
    unsigned char unknown_008[0x10];
    int cpu_vertical_mode;
    int cpu_horizontal_mode;
    unsigned char unknown_020[0x48];
    unsigned short first_control_low_bits;
    unsigned char unknown_06a[0x66];
    unsigned short second_control_low_bits;
    unsigned char unknown_0d2[0x1e];
    unsigned char publish_flags;
    unsigned char unknown_0f1[0x13];
    SynchronizedInputState *input_104;
    unsigned char unknown_108[0x1c];
    CriticalSectionWrapper lock_124;
    unsigned char published;
    unsigned char consumed;

    unsigned char poll_synchronized_input();
    void update_local_practice_battle_controls_427190();
    void publish_synchronized_control_bits_427ac0();
    void save_battle_setup_slot(signed char slot, MatchSetup *setup);
    void configure_watch_player(signed char slot, MatchSetup *setup);
    void load_battle_setup_slot(signed char slot, MatchSetup *setup);
    void configure_session_input(signed char character_key, int game_mode);
    void queue_control_word(unsigned short packed_control_bits);
    unsigned short peek_front_control_word(unsigned short *output);
    void collect_battle_control_bits_42a560();
};

typedef char BattleInputGate_input_offset_must_be_0x104[
    offsetof(BattleInputGate, input_104) == 0x104 ? 1 : -1];
typedef char BattleInputGate_lock_offset_must_be_0x124[
    offsetof(BattleInputGate, lock_124) == 0x124 ? 1 : -1];
typedef char BattleInputGate_consumed_offset_must_be_0x141[
    offsetof(BattleInputGate, consumed) == 0x141 ? 1 : -1];
typedef char FighterControlInput_size_must_be_0x64[
    sizeof(FighterControlInput) == 0x64 ? 1 : -1];

struct BattleController : ::Environment {
    virtual int unused_vslot_00();
    virtual int unused_vslot_04();
    virtual int unused_vslot_08();
    virtual int unused_vslot_0c();
    virtual int run_phase_0_470940();
    virtual int run_phase_1_470940();
    virtual int run_phase_2_470940();
    virtual int run_phase_3_470940();
    virtual int run_phase_4_470940();
    virtual int run_phase_5_470940();
    virtual int run_phase_6_470940();
    virtual int unused_vslot_2c();
    virtual int unused_vslot_30();
    virtual void dispatch_round_phase_34(int phase);

    unsigned frame_counter;
    unsigned char unknown_08[0x04];
    Character *fighter_0c;
    Character *fighter_10;
    unsigned char unknown_14[0x70];
    int result_84;
    int phase_88;
    PostSequenceContextView *post_sequence_context;
    unsigned char field_90;
    unsigned char transition_flag;
    unsigned char unknown_92[0x02];
    int outcome_band;
    int tally_second;
    int tally_third;
    int phase_a0;
    unsigned char transition;
    unsigned char unknown_a5[3];

    void initialize_or_transition(MatchSetup *setup);
    void prepare_match_roster();
    void initialize_round_state();
    void publish_fighter_terminal_effect(Character *fighter);
    void advance_round_resolution();
    int reset_battle_round_470780();
    int dispatch_battle_state_frame_470940();
    void initialize_battle_fighter_pair_46a490();

};

typedef char BattleController_observed_prefix_must_be_0xa8[
    sizeof(BattleController) == 0xa8 ? 1 : -1];
typedef char SceneExitTransition_size_must_be_0x78[
    sizeof(SceneExitTransition) == 0x78 ? 1 : -1];

} // namespace th105
