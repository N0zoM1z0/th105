#pragma once

#include "battle/animation/EffectSprite.hpp"
#include "engine/TextureHandleValue.hpp"

#include <stddef.h>
#include <vector>

namespace th105 {

// Current RTTI/vtable and exact lifetime code close this as the common
// polymorphic background/render entry.  The base vtable owns the scalar
// deleting destructor followed by five pure-virtual phase/render slots.
struct BackgroundBase {
    virtual ~BackgroundBase();
    virtual void update() = 0;
    virtual void render_front() = 0;
    virtual void render_middle() = 0;
    virtual void render_back() = 0;
    virtual void apply_stage_projection(CSpriteEx *sprite) = 0;

    std::vector<DesignTextureHandle> handles_a;
    std::vector<CEffectSprite> sprites_a;
    std::vector<DesignTextureHandle> handles_b;
    std::vector<CEffectSprite> sprites_b;
    float value_44;
    float value_48;
    float value_4c;
    float value_50;
    float value_54;
    float value_58;
    int transition_state;
    float transition_value;

    BackgroundBase();
    void initialize_common(int background_id, int variant);
    void set_transition(int state, float value);
    void step_transition();
    void render_base_sprites();

    void set_runtime_position(float x, float y, float z)
    {
        value_50 = x;
        value_54 = y;
        value_58 = z;
    }

    void set_runtime_offset(float x, float y)
    {
        value_44 = x;
        value_48 = y;
    }
};

typedef char BackgroundBase_handles_a_offset_must_be_0x04[
    offsetof(BackgroundBase, handles_a) == 0x04 ? 1 : -1];
typedef char BackgroundBase_sprites_a_offset_must_be_0x14[
    offsetof(BackgroundBase, sprites_a) == 0x14 ? 1 : -1];
typedef char BackgroundBase_handles_b_offset_must_be_0x24[
    offsetof(BackgroundBase, handles_b) == 0x24 ? 1 : -1];
typedef char BackgroundBase_sprites_b_offset_must_be_0x34[
    offsetof(BackgroundBase, sprites_b) == 0x34 ? 1 : -1];
typedef char BackgroundBase_value_44_offset_must_be_0x44[
    offsetof(BackgroundBase, value_44) == 0x44 ? 1 : -1];
typedef char BackgroundBase_transition_state_offset_must_be_0x5c[
    offsetof(BackgroundBase, transition_state) == 0x5c ? 1 : -1];
typedef char BackgroundBase_transition_value_offset_must_be_0x60[
    offsetof(BackgroundBase, transition_value) == 0x60 ? 1 : -1];
typedef char BackgroundBase_size_must_be_0x64[
    sizeof(BackgroundBase) == 0x64 ? 1 : -1];

} // namespace th105
