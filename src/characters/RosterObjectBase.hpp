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
    // Work slots: each action of the object gives them its own meaning.
    short work_short_0;
    short work_short_1;
    short work_short_2;
    short work_short_3;
    short work_short_4;
    unsigned char unknown_36e[2];
    float work_float_0;
    float work_float_1;
    float work_float_2;
    float work_float_3;
    float work_float_4;
    short graze_count;
    short clash_count;

    // Shared by every fighter's objects; each instantiation compiles to the
    // same code, and the linker keeps one body per helper.
    void *spawn_unparented_related_object(int action_id, float x, float y, signed char facing,
                                          signed char draw_layer, const unsigned *copied_words,
                                          int copied_word_count);
    void *spawn_parented_related_object(int action_id, float x, float y, signed char facing,
                                        signed char draw_layer, const unsigned *copied_words,
                                        int copied_word_count);
    th105::Character *position_relative_to_owner_offsets(int x_offset, int y_offset);
    void update_ping_pong_motion_and_periodic_spawn();
    unsigned char emit_repeated_effects_for_owner_state(int mode, int effect_200_count,
                                                        int effect_201_count);
    // Count a graze (result 6); restore the hit and clear the result
    // unless a positive limit has been reached.
    unsigned char advance_state_six_counter_conditional(int limit);
    // Count a clash interruption or resistance, not an overpower result.
    // A positive limit leaves the result and hit count intact when reached.
    unsigned char count_recoverable_clash(int limit);
    // The shared entry of object action 980: random spin and speed, offsets
    // from the owner, then the launch at the spawn heading.
    void continue_action_980();
};
