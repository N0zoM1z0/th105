#pragma once

#include "characters/CharacterObject.hpp"

#include <stddef.h>

class SystemEffectObjectBase : public CObjectBase, public AnimationObjectBase {
public:
    SystemEffectObjectBase() : resource_handle(0) {}
    virtual ~SystemEffectObjectBase();
    virtual void update_state() = 0;
    virtual void reset_state() = 0;
    virtual void render_effect();

    th105::DesignTextureHandle resource_handle;
};

class SystemEffectObject : public SystemEffectObjectBase {
public:
    virtual void update_state();
    virtual void reset_state();

    enum DisplayProfile { DISPLAY_STILL = 0, DISPLAY_DRIFT_RIGHT = 1, DISPLAY_STILL_EXTENDED = 2 };

    int display_profile;
    // Zero while fading in; continues through the hold and fade-out.
    int post_fade_in_tick;
};

typedef char
    SystemEffectObjectBase_size_must_be_0x13c[sizeof(SystemEffectObjectBase) == 0x13c ? 1 : -1];
typedef char SystemEffectObjectBase_resource_offset_must_be_0x138
    [offsetof(SystemEffectObjectBase, resource_handle) == 0x138 ? 1 : -1];
typedef char SystemEffectObject_size_must_be_0x144[sizeof(SystemEffectObject) == 0x144 ? 1 : -1];
typedef char SystemEffectObject_display_offsets
    [offsetof(SystemEffectObject, color_alpha) == 0x11b &&
             offsetof(SystemEffectObject, display_profile) == 0x13c &&
             offsetof(SystemEffectObject, post_fade_in_tick) == 0x140
         ? 1
         : -1];
