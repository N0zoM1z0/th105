#include "battle/animation/AnimationSpriteState.hpp"
#include "characters/AnimationSequenceVirtuals.hpp"
#include "characters/CharacterObjectRuntime.hpp"
#include "battle/animation/AttackObject.hpp"

#include <stddef.h>

namespace th105 {

int __cdecl selector_random_roll(int limit);

struct ObjectAction980OwnerView {
    unsigned char unknown_000[0xec];
    float position_x;
    float position_y;
};

class ObjectAction980View {
public:
    virtual void scalar_delete_slot_00();
    virtual int set_action_sequence_and_finalize(short action, int sequence);
    virtual int set_action_and_finalize(short action);
    // Slot +0x0C consumes a signed word in one four-byte argument slot.
    // This view reproduces the complete 323-byte shared continuation.
    virtual int select_sequence(short sequence);
    virtual int reset_sequence();
    virtual unsigned char next_sequence_block();
    virtual int previous_sequence_block();
    virtual int set_sequence_frame(short frame);
    virtual unsigned char next_sequence_frame();
    virtual int previous_sequence_frame();
    virtual void update_slot_28();
    virtual void render_main();
    virtual void render_to_battle_scene();
    virtual void prepare_render_transform();
    virtual void render_color_mode();
    virtual void initialize_action_entry();

    void continue_action_980();

    AnimationSpriteState sprite_state;
    unsigned char unknown_130[0x0c];
    short current_action;
    short sequence_index;
    unsigned char unknown_140[0x200];
    float *spawn_params;
    unsigned char unknown_344[0x04];
    ObjectAction980OwnerView *owner_character;
    unsigned char unknown_34c[0x18];
    short work_short_0;
    short work_short_1;
    unsigned char unknown_368[0x08];
    float work_float_0;
    float work_float_1;

    AnimationObjectBase *motion_core()
    {
        return reinterpret_cast<AnimationObjectBase *>(
            reinterpret_cast<unsigned char *>(this) + 4);
    }

    float &velocity_y()
    {
        return *reinterpret_cast<float *>(
            reinterpret_cast<unsigned char *>(this) + 0xf8);
    }
};

typedef char ObjectAction980_sequence_offset[
    offsetof(ObjectAction980View, sequence_index) == 0x13e ? 1 : -1];
typedef char ObjectAction980_heading_offset[
    offsetof(ObjectAction980View, spawn_params) == 0x340 ? 1 : -1];
typedef char ObjectAction980_owner_offset[
    offsetof(ObjectAction980View, owner_character) == 0x348 ? 1 : -1];
typedef char ObjectAction980_state_offset[
    offsetof(ObjectAction980View, work_float_0) == 0x370 ? 1 : -1];

__forceinline static float unsigned_random_as_float(int limit)
{
    return static_cast<float>(
        static_cast<unsigned int>(selector_random_roll(limit)));
}

void ObjectAction980View::continue_action_980()
{
    if (spawn_params[2] > 0.0f)
        select_sequence(static_cast<int>(spawn_params[2]));

    if (sequence_index == 0) {
        work_float_0 = unsigned_random_as_float(360);
        float const scaled_random = unsigned_random_as_float(10) * 0.01f;
        work_float_1 = scaled_random + 2.0f;

        ObjectAction980OwnerView *const owner = owner_character;
        work_short_0 = static_cast<short>(
            static_cast<int>(sprite_state.position_x - owner->position_x));
        work_short_1 = static_cast<short>(
            static_cast<int>(sprite_state.position_y - owner->position_y));
    }

    if (sequence_index == 1) {
        motion_core()->set_velocity_polar(
            spawn_params[0], spawn_params[1]);
        velocity_y() = 1.0f;
        float const scale =
            unsigned_random_as_float(5) * 0.01f + 0.2f;
        reinterpret_cast<unsigned char *>(this)[0x113] = 0;
        sprite_state.scale_x = scale;
        sprite_state.scale_y = scale;
        work_float_0 = 0.0f;
    }
}

} // namespace th105
