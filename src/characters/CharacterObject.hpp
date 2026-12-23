#pragma once

#include "battle/animation/AttackObject.hpp"
#include "engine/RenderBlendModes.hpp"

#include <stddef.h>

namespace th105 {
class SecondaryAnimation;
}

// Initialization-bearing four-byte handle view. The ordinary unsigned API is
// preserved while construction belongs to the value, before the base body.
class ObjectHandleValue {
public:
    ObjectHandleValue() : value(0) {}
    operator unsigned() const { return value; }
    ObjectHandleValue &operator=(unsigned token)
    {
        value = token;
        return *this;
    }

    unsigned value;
};

class CObjectBase {
public:
    CObjectBase() { active = 1; }

    // Request retirement. The manager releases only zero after the update.
    void retire() { --active; }

    int active;
    ObjectHandleValue pool_handle;
};

typedef char ObjectHandleValue_size_must_be_4[sizeof(ObjectHandleValue) == 4 ? 1 : -1];

class CharacterObject : public CObjectBase, public AttackObject {
public:
    CharacterObject();
    virtual ~CharacterObject();
    virtual void on_manager_callback(); // +0x40

    // Turn the heading in spawn_params[SpawnParamHeading] toward the opponent, by at most
    // max_step degrees.
    void turn_heading_toward_related(float heading_bias, float max_step, float y_offset);
    void release_secondary_animation_renderer();
    void render_group_callback(signed char group);
    // 0x004937D0: the manager's per-frame update, held while the fighter's
    // time is stopped unless the object runs through it, and while hit stop
    // lasts.
    void update_for_manager();
    // 0x00493880
    void replace_opponent(th105::Character *old_opponent, th105::Character *new_opponent);
    void set_secondary_animation_alpha(unsigned char alpha);
    void set_secondary_animation_sampling(unsigned char append, unsigned char expire);
    void replace_secondary_animation(short key, float half_width, int sample_span_limit,
                                     int subdivisions_per_span, int blend_mode);

    th105::SecondaryAnimation *secondary_renderer;
    signed char draw_layer;
    // The spawner's parameter words. Most objects read the first three in
    // this order; the others name the role an object's handlers give a word.
    enum SpawnParam {
        SpawnParamHeading = 0,
        SpawnParamSpeed = 1,
        SpawnParamVariant = 2,
        SpawnParamAmplitude0 = 0,
        SpawnParamAngle0 = 0,
        SpawnParamOffsetX0 = 0,
        SpawnParamScale0 = 0,
        SpawnParamSelector0 = 0,
        SpawnParamSpin0 = 0,
        SpawnParamTargetX0 = 0,
        SpawnParamTilt0 = 0,
        SpawnParamVariant0 = 0,
        SpawnParamVelocityX0 = 0,
        SpawnParamAmplitude1 = 1,
        SpawnParamAngle1 = 1,
        SpawnParamDuration1 = 1,
        SpawnParamFrame1 = 1,
        SpawnParamGrowth1 = 1,
        SpawnParamHealth1 = 1,
        SpawnParamLimit1 = 1,
        SpawnParamOffsetY1 = 1,
        SpawnParamRadius1 = 1,
        SpawnParamScale1 = 1,
        SpawnParamSelector1 = 1,
        SpawnParamSpin1 = 1,
        SpawnParamSpread1 = 1,
        SpawnParamTargetY1 = 1,
        SpawnParamTurn1 = 1,
        SpawnParamVelocityX1 = 1,
        SpawnParamVelocityY1 = 1,
        SpawnParamOrdinal2 = 2,
        SpawnParamAngle3 = 3,
        SpawnParamDelay3 = 3,
        SpawnParamDuration3 = 3,
        SpawnParamFrame3 = 3,
        SpawnParamGrowth3 = 3,
        SpawnParamHeading3 = 3,
        SpawnParamLimit3 = 3,
        SpawnParamOrdinal3 = 3,
        SpawnParamScale3 = 3,
        SpawnParamSelector3 = 3,
        SpawnParamSpin3 = 3,
        SpawnParamDuration4 = 4,
        SpawnParamHeading4 = 4
    };
    float *spawn_params;
    short ignores_time_stop;
    short unused_constructor_word;
};

typedef char CObjectBase_size_must_be_0x08[sizeof(CObjectBase) == 0x08 ? 1 : -1];
typedef char
    CharacterObject_state_offset_must_be_0x330[offsetof(CharacterObject, active) == 0x330 ? 1 : -1];
typedef char CharacterObject_handle_offset_must_be_0x334
    [offsetof(CharacterObject, pool_handle) == 0x334 ? 1 : -1];
typedef char CharacterObject_size_must_be_0x348[sizeof(CharacterObject) == 0x348 ? 1 : -1];
