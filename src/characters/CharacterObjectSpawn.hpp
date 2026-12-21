#pragma once

#include "CharacterObjectManager.hpp"

#include <string.h>

// Spawn an object for the owner fighter: link it under parent, copy the
// script words into spawn_params and start action_id at (x, y).
template <typename FighterType, typename ObjectType>
CharacterObject *CharacterObjectManager<FighterType, ObjectType>::spawn_object(
    CharacterObject *parent, th105::Character *credited_fighter, int action_id,
    float x, float y, signed char facing, unsigned char draw_layer,
    const unsigned *copied_words, int copied_word_count)
{
    ObjectType *object = this->acquire_and_link_object();

    FighterType *owner = owner_fighter;
    object->owner_character = owner;
    object->attack_state.owner_fighter = owner;
    object->texture_handles = owner->texture_handles;
    object->attack_state.action_tree = owner->attack_state.action_tree;

    if (parent != 0) {
        ObjectType *original_parent = static_cast<ObjectType *>(parent);
        object->parent_object = original_parent;
        parent = object;
        original_parent->child_objects.push_back(static_cast<ObjectType *>(parent));
    }

    if (copied_word_count > 0) {
        object->spawn_params = new float[copied_word_count];
        if (copied_words != 0) {
            memcpy(
                object->spawn_params,
                copied_words,
                copied_word_count * sizeof(unsigned));
        }
    }

    object->attack_state.credited_fighter = credited_fighter;
    object->attack_state.opponent = credited_fighter->attack_state.opponent;
    object->position_x = x;
    object->facing = facing;
    object->position_y = y;

    object->draw_layer = draw_layer;
    object->set_action(action_id);
    return object;
}
