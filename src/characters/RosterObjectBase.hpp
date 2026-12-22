#pragma once

#include "CharacterObject.hpp"
#include "RosterOwnedObjects.hpp"

#include <deque>
#include <stddef.h>

namespace th105 {
class Character;
}

// The intermediate base owns the child deque, not the children. Destruction
// unlinks both directions before CharacterObject releases its own resources.
// Which hit reactions of the owner break up a summoned object.
enum OwnerHitScatter {
    ScatterOnOwnerHit = 0,    // any hit reaction, 50..149
    ScatterOnOwnerAirHit = 1  // only past the air hit, 71..149
};

template <typename FighterType, typename ObjectType>
class CharacterObjectEx : public CharacterObject {
public:
    __forceinline CharacterObjectEx()
    {
        parent_object = 0;
    }
    virtual ~CharacterObjectEx();

    FighterType *owner_character;
    ObjectType *parent_object;                  // Borrowed; cleared by the parent.
    std::deque<ObjectType *> child_objects;       // Borrowed entries; pool owns the objects.
    // Work slots: each action of the object gives them its own meaning. Where
    // one action uses a slot in a single role, it uses the alias naming that role.
    union { short work_short_0; short count_0; short degrees_0; short delay_0; short flag_0; short random_0; short state_0; };
    union { short work_short_1; short count_1; short flag_1; short heading_1; short limit_1; short random_1; };
    union { short work_short_2; short count_2; short flag_2; short limit_2; short random_2; short turn_2; };
    union { short work_short_3; short count_3; short delay_3; short flag_3; short step_3; };
    union { short work_short_4; short count_4; short flag_4; short state_4; short step_4; };
    union { float work_float_0; float alpha_0; float angle_0; float counter_0; float ease_0; float factor_0; float growth_0; float offset_0; float rate_0; float roll_0; float saved_x_0; float scale_0; float speed_0; float spin_0; float target_x_0; float velocity_0; };
    union { float work_float_1; float alpha_1; float angle_1; float counter_1; float ease_1; float growth_1; float offset_1; float rate_1; float roll_1; float saved_y_1; float scale_1; float speed_1; float spin_1; float velocity_1; };
    union { float work_float_2; float angle_2; float ease_2; float factor_2; float roll_2; float scale_2; };
    union { float work_float_3; float angle_3; float scale_3; float target_y_3; float velocity_3; };
    union { float work_float_4; float speed_4; float target_x_4; float velocity_4; };
    short graze_count;
    short clash_count;

    // Shared by every fighter's objects; each instantiation compiles to the
    // same code, and the linker keeps one body per helper.
    void *spawn_unparented_related_object(int action_id, float x, float y, signed char facing,
                                          signed char draw_layer, const float *copied_words,
                                          int copied_word_count);
    void *spawn_parented_related_object(int action_id, float x, float y, signed char facing,
                                        signed char draw_layer, const float *copied_words,
                                        int copied_word_count);
    th105::Character *position_relative_to_owner_offsets(int x_offset, int y_offset);
    void update_ping_pong_motion_and_periodic_spawn();
    unsigned char emit_repeated_effects_for_owner_state(int mode, int big_orb_count,
                                                        int small_orb_count);
    // Count a graze (result 6); restore the hit and clear the result
    // unless a positive limit has been reached.
    unsigned char count_projectile_graze(int limit);
    // Count a clash interruption or resistance, not an overpower result.
    // A positive limit leaves the result and hit count intact when reached.
    unsigned char count_recoverable_clash(int limit);
    // The shared entry of object action 980: random spin and speed, offsets
    // from the owner, then the launch at the spawn heading.
    void start_common_particle();
};
