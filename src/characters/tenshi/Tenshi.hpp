#pragma once

#include "characters/CharacterEx.hpp"

namespace th105 {
struct TenshiEvent130;
}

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
    __forceinline void aim(float low,float high);
    __forceinline void burst848(int offset,float mode);
    __forceinline void burst_payload(float *p,float count,double step,int xoff,double yoff,bool surface,int object);
    __forceinline short card();
    __forceinline void dash825();
    __forceinline void dash_dust(bool reverse);
    __forceinline void dash_effects(bool reverse,double height,bool ahead);
    __forceinline void effect127_pair();
    __forceinline th105::TenshiEvent130 * event_owner();
    __forceinline void ground_face();
    __forceinline void idle_motion();
    __forceinline void pair_821();
    __forceinline void recover_air_sequence();
    __forceinline void reset_action_scratch();
    __forceinline void ring_801(double height);
    __forceinline void spell_flash(int xoff,double yoff,int outcome);
};

typedef char TenshiAllocationSize[sizeof(Tenshi) == 0x844 ? 1 : -1];
