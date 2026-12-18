#pragma once

#include "characters/CharacterEx.hpp"

// The Tenshi fighter (RTTI .?AVTenshi@@); its own state follows CharacterEx at +0x7A4.
class Tenshi : public th105::CharacterEx {
public:
    explicit Tenshi(const th105::MatchSetup::Side *setup);
    virtual void update_slot_28();
    virtual void finalize_action();
    virtual void initialize_battle_state();
    virtual void dispatch_input();
    virtual void update_cpu_action_policy();
    virtual void update_control_mode();
    virtual unsigned char handle_character_event(int event_code);

    float terrain_y[8];
    float pillar_x[12];
    float pillar_y[12];
    float value_824;
    float field_828;
    unsigned char byte_82c;
    unsigned char unknown_82d;
    short word_82e;
    short word_830;
    unsigned char unknown_832[2];
    int field_834;
    int field_838;
    int field_83c;
    short word_840;
    unsigned char unknown_842[2];
};

typedef char TenshiAllocationSize[sizeof(Tenshi) == 0x844 ? 1 : -1];
