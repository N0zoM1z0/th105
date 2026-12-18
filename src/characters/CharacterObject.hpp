#pragma once

#include "battle/animation/AttackObject.hpp"

#include <stddef.h>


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
    CObjectBase()
    {
        active = 1;
    }

    unsigned active;
    ObjectHandleValue pool_handle;
};

typedef char ObjectHandleValue_size_must_be_4[
    sizeof(ObjectHandleValue) == 4 ? 1 : -1];


class CharacterObject : public CObjectBase, public AttackObject {
public:
    CharacterObject();
    virtual ~CharacterObject();
    virtual void on_manager_callback(); // +0x40

    unsigned field_338;
    unsigned char draw_layer;
    unsigned char unknown_33d[0x03];
    unsigned *spawn_params;
    short field_344;
    short field_346;
};


typedef char CObjectBase_size_must_be_0x08[
    sizeof(CObjectBase) == 0x08 ? 1 : -1];
typedef char CharacterObject_state_offset_must_be_0x330[
    offsetof(CharacterObject, active) == 0x330 ? 1 : -1];
typedef char CharacterObject_handle_offset_must_be_0x334[
    offsetof(CharacterObject, pool_handle) == 0x334 ? 1 : -1];
typedef char CharacterObject_size_must_be_0x348[
    sizeof(CharacterObject) == 0x348 ? 1 : -1];
