#include "RosterObjectPools.hpp"

#include <cstring>


namespace th105 {

namespace {

__forceinline unsigned &owner_field(void *owner, unsigned offset)
{
    return *reinterpret_cast<unsigned *>(
        reinterpret_cast<unsigned char *>(owner) + offset);
}

} // namespace


#define TH105_DEFINE_ROSTER_OBJECT_SPAWN(FighterName)                         \
::FighterName##Object *FighterName##ObjectManager::spawn_object(              \
    ::FighterName##Object *parent,                                            \
    ::FighterName##Object *related,                                           \
    int action_id,                                                            \
    float x,                                                                  \
    float y,                                                                  \
    signed char facing,                                                       \
    unsigned char draw_layer,                                                  \
    const unsigned *copied_words,                                             \
    int copied_word_count)                                                    \
{                                                                             \
    FighterName##Object *object = base_04.acquire_and_link_object();          \
                                                                              \
    void *owner = owner_64;                                                   \
    object->owner_character = owner;                                                \
    object->state_158.owner_fighter = owner;                                      \
    object->owner_field_000 = owner_field(owner, 0x130);                      \
    object->state_158.action_tree = owner_field(owner, 0x160);            \
                                                                              \
    if (parent != 0) {                                                        \
        FighterName##Object *original_parent = parent;                        \
        object->parent_object = original_parent;                                 \
        parent = object;                                                      \
        original_parent->child_objects.push_back(parent);                    \
    }                                                                         \
                                                                              \
    if (copied_word_count > 0) {                                              \
        object->spawn_params = new unsigned[copied_word_count];           \
        if (copied_words != 0) {                                              \
            memcpy(                                                           \
                object->spawn_params,                                     \
                copied_words,                                                 \
                copied_word_count * sizeof(unsigned));                       \
        }                                                                     \
    }                                                                         \
                                                                              \
    object->state_158.related_object = related;                                  \
    object->state_158.opponent = related->state_158.opponent;           \
    object->sprite_state.position_x = x;                                      \
    object->sprite_state.facing = facing;                            \
    object->sprite_state.position_y = y;                                      \
                                                                              \
    object->draw_layer = draw_layer;                                            \
    object->set_action(action_id);                                            \
    return object;                                                            \
}

TH105_DEFINE_ROSTER_OBJECT_SPAWN(Reimu)
TH105_DEFINE_ROSTER_OBJECT_SPAWN(Marisa)
TH105_DEFINE_ROSTER_OBJECT_SPAWN(Alice)
TH105_DEFINE_ROSTER_OBJECT_SPAWN(Patchouli)
TH105_DEFINE_ROSTER_OBJECT_SPAWN(Youmu)
TH105_DEFINE_ROSTER_OBJECT_SPAWN(Remilia)
TH105_DEFINE_ROSTER_OBJECT_SPAWN(Yuyuko)
TH105_DEFINE_ROSTER_OBJECT_SPAWN(Yukari)
TH105_DEFINE_ROSTER_OBJECT_SPAWN(Suika)
TH105_DEFINE_ROSTER_OBJECT_SPAWN(Udonge)
TH105_DEFINE_ROSTER_OBJECT_SPAWN(Komachi)
TH105_DEFINE_ROSTER_OBJECT_SPAWN(Aya)
TH105_DEFINE_ROSTER_OBJECT_SPAWN(Iku)
TH105_DEFINE_ROSTER_OBJECT_SPAWN(Tenshi)

#undef TH105_DEFINE_ROSTER_OBJECT_SPAWN

} // namespace th105
