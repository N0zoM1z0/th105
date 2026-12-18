#pragma once

#include "CharacterObject.hpp"
#include "RosterOwnedObjects.hpp"

#include <deque>
#include <stddef.h>

namespace th105 {
class Character;
}

// The intermediate base owns parent/child links and destroys them before
// CharacterObject releases the copy buffer and secondary animation.
template <typename FighterType, typename ObjectType>
class CharacterObjectEx : public CharacterObject {
public:
    __forceinline CharacterObjectEx()
    {
        parent_object = 0;
    }
    virtual ~CharacterObjectEx();

    FighterType *owner_character;
    ObjectType *parent_object;
    std::deque<ObjectType *> child_objects;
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
    short work_short_5;

    // Shared by every fighter's objects; each instantiation compiles to the
    // same code, and the linker keeps one body per helper.
    void *spawn_unparented_related_object(int action_id, float x, float y, unsigned char facing,
                                          signed char draw_layer, const unsigned *copied_words,
                                          int copied_word_count);
    void *spawn_parented_related_object(int action_id, float x, float y, unsigned char facing,
                                        signed char draw_layer, const unsigned *copied_words,
                                        int copied_word_count);
    th105::Character *position_relative_to_owner_offsets(int x_offset, int y_offset);
    void update_ping_pong_motion_and_periodic_spawn();
    unsigned char emit_repeated_effects_for_owner_state(int mode, int effect_200_count,
                                                        int effect_201_count);
    // Count a graze (collision result 6) or a hit result (4 or 8); true once
    // the count reaches limit, otherwise the result is cleared for another hit.
    unsigned char advance_state_six_counter_conditional(int limit);
    unsigned char advance_phase_counter_conditional(int limit);
    // The shared entry of object action 980: random spin and speed, offsets
    // from the owner, then the launch at the spawn heading.
    void continue_action_980();
};
