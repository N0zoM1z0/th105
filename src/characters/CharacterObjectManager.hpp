#pragma once

#include "TObjectManagerBase.hpp"

class AttackObject;

class ICharacterObjectManager {
public:
    virtual ~ICharacterObjectManager() {}
    // `related` is the object or the fighter the new object belongs to; both
    // are AttackObjects at offset zero.
    virtual CharacterObject *spawn_object(
        CharacterObject *parent, AttackObject *related, int action,
        float x, float y, signed char facing, unsigned char group,
        const unsigned *words, int word_count) = 0;
    virtual void release_all() = 0;
    virtual void invoke_slot_40_each() = 0;
    virtual void update_objects() = 0;
    virtual void render_group_each(signed char group) = 0;
    virtual void invoke_slot_30_each() = 0;
    virtual void render_each() = 0;
    virtual void replace_parent_each(CharacterObject *old_parent, CharacterObject *new_parent) = 0;
    virtual std::list<CharacterObject *> &objects() = 0;
};

template <typename FighterType, typename ObjectType>
class CharacterObjectManager
    : public ICharacterObjectManager,
      public TObjectManagerBase<ObjectType, CharacterObject> {
public:
    explicit CharacterObjectManager(FighterType *owner);

    virtual CharacterObject *spawn_object(
        CharacterObject *parent, AttackObject *related, int action,
        float x, float y, signed char facing, unsigned char group,
        const unsigned *words, int word_count);
    virtual void release_all();
    virtual void invoke_slot_40_each();
    virtual void update_objects();
    virtual void render_group_each(signed char group);
    virtual void invoke_slot_30_each();
    virtual void render_each();
    virtual void replace_parent_each(CharacterObject *old_parent, CharacterObject *new_parent);
    virtual std::list<CharacterObject *> &objects();

    FighterType *owner_64;
};
