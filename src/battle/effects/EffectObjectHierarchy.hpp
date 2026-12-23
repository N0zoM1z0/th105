#pragma once

#include "characters/CharacterObject.hpp"
#include "battle/effects/PatternData.hpp"
#include <map>

#include <stddef.h>

namespace th105 { class Character; }

// Current 1.06a RTTI for CSelectObject and InfoEffectObject proves a shared
// completed-object hierarchy: polymorphic AnimationObject is the primary base
// at +0, while the non-polymorphic CObjectBase handle state is laid out at
// +0x158.  Keeping the source declaration order CObjectBase, AnimationObject
// preserves the observed base-construction order while VC8 still makes the
// polymorphic base primary in the physical object.
class EffectObjectBase : public CObjectBase, public AnimationObject {
public:
    EffectObjectBase() {}
    virtual void select_sequence(short sequence);
    virtual void reset_sequence();
    virtual unsigned char next_sequence_block();
    virtual void previous_sequence_block();
    virtual void set_sequence_frame(short frame);
    virtual unsigned char next_sequence_frame();
    virtual void previous_sequence_frame();
    virtual void update_action();
    virtual void initialize_effect_action() = 0;

    void apply_sequence_frame();
    // AnimationObject::emit_effect (0x00435240) as the effect sources declare
    // it, with int id and facing; identical-code folding merged the two.
    void emit_effect(int effect_id, float x, float y, int facing, int layer);

    std::map<int, th105::PatternData *> *action_tree;
    // The object that emitted the effect; 0 once that object is released.
    AnimationObject *emitter;
    th105::PatternData *sequence_block;
    signed char render_layer;

    // The emitter for effects that only fighters emit.
    __forceinline th105::Character *emitter_fighter() const
    {
        return reinterpret_cast<th105::Character *>(emitter);
    }

    void render_if_layer(signed char layer);
    void forget_emitter(AnimationObject *released);
};

class CSelectObject : public EffectObjectBase {
public:
    CSelectObject() {}
    virtual void prepare_render_transform();
    virtual void initialize_effect_action();
};

class InfoEffectObject : public EffectObjectBase {
public:
    enum BannerAction {
        RoundNumberBanner = 20,
        FightBanner = 21,
        CardAuraLarge = 30,
        CardAuraSmall = 31
    };
    enum SpiritOrbAction {
        SpiritOrbCrushed = 1,
        SpiritOrbRestored = 2
    };
    enum RoundIntroAction {
        FirstRoundIntro = 10,
        SecondRoundIntro = 11,
        FinalRoundIntro = 12,
        StoryRoundIntro = 13,
        RoundStartCue = 15
    };
    // The knock-out banners; each emits the burst, which plays its sound.
    enum KnockoutAction {
        RoundKnockoutBanner = 16,
        MatchKnockoutBanner = 17,
        StoryKnockoutBanner = 18,
        KnockoutBurst = 22
    };
    enum CardReadyAction {
        FirstCardReadyGlow = 32,
        FollowingCardReadyGlow = 33
    };

    InfoEffectObject() {}
    virtual void update_action();
    virtual void prepare_render_transform();
    virtual void initialize_effect_action();
    // 0x006609C0: a HUD effect; the object only provides the call.
    InfoEffectObject *emit_info_effect(int effect_id, float x, float y, int facing, int flag);
    // 0x006609F0: send the HUD's round-start request to the active battle.
    void set_round_start_request(int value);

    // How far the effect slides with the HUD: 1 down, -1 up, 0 not at all.
    float slide_factor;
    float fade_timer;
};

class WeatherEffectObject : public EffectObjectBase {
public:
    virtual void update_action();
    virtual void initialize_effect_action();
    // Set once the weather has moved on; the effect then fades out.
    int retiring;
    // The weather (g_event_runtime_state, 16 for none) the effect belongs to.
    int spawn_weather;
    float drift;
    float unread_action_value;
};

class EffectObject : public EffectObjectBase {
public:
    virtual void update_action();
    virtual void initialize_effect_action();
    // Per-action scratch: a growth rate, a fade phase, an alpha decay or a spin.
    union { float work_float_0; float fade_0; float growth_0; float phase_0; float unread_float_0; };
    union { float work_float_1; float spin_1; };
};

typedef char EffectObjectBase_size_must_be_0x170[
    sizeof(EffectObjectBase) == 0x170 ? 1 : -1];
typedef char EffectObjectBase_state_offset_must_be_0x158[
    offsetof(EffectObjectBase, active) == 0x158 ? 1 : -1];
typedef char EffectObjectBase_handle_offset_must_be_0x15c[
    offsetof(EffectObjectBase, pool_handle) == 0x15c ? 1 : -1];
typedef char EffectObjectBase_tree_offset[offsetof(EffectObjectBase, action_tree) == 0x160 ? 1 : -1];
typedef char EffectObjectBase_block_offset[offsetof(EffectObjectBase, sequence_block) == 0x168 ? 1 : -1];
typedef char EffectObjectBase_emitter_offset_must_be_0x164[
    offsetof(EffectObjectBase, emitter) == 0x164 ? 1 : -1];
typedef char EffectObjectBase_layer_offset_must_be_0x16c[
    offsetof(EffectObjectBase, render_layer) == 0x16c ? 1 : -1];
typedef char CSelectObject_size_must_be_0x170[
    sizeof(CSelectObject) == 0x170 ? 1 : -1];
typedef char InfoEffectObject_size_must_be_0x178[
    sizeof(InfoEffectObject) == 0x178 ? 1 : -1];
typedef char WeatherEffectObjectSize[sizeof(WeatherEffectObject) == 0x180 ? 1 : -1];
typedef char WeatherEffectObject_retiring[offsetof(WeatherEffectObject, retiring) == 0x170 ? 1 : -1];
typedef char EffectObject_work_float_0[offsetof(EffectObject, work_float_0) == 0x170 ? 1 : -1];
typedef char EffectObjectSize[sizeof(EffectObject) == 0x178 ? 1 : -1];
