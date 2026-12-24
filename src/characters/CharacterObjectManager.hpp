#pragma once

#include "TObjectManagerBase.hpp"

class AttackObject;
namespace th105 {
class Character;
}

class ICharacterObjectManager {
public:
    virtual ~ICharacterObjectManager() {}
    // Credit can differ from the manager's fighter, for example after reflection.
    virtual CharacterObject *spawn_object(CharacterObject *parent,
                                          th105::Character *credited_fighter, int action, float x,
                                          float y, signed char facing, unsigned char group,
                                          const float *params, int param_count) = 0;
    virtual void release_all() = 0;
    virtual void run_manager_callbacks() = 0;
    virtual void update_objects() = 0;
    virtual void render_group_each(signed char group) = 0;
    virtual void render_stage_projections_each() = 0;
    virtual void render_each() = 0;
    // When a fighter is replaced, retarget the objects aimed at it.
    virtual void replace_opponent_each(th105::Character *old_opponent,
                                       th105::Character *new_opponent) = 0;
    virtual std::list<CharacterObject *> &objects() = 0;
};

template <typename FighterType, typename ObjectType>
class CharacterObjectManager : public ICharacterObjectManager,
                               public TObjectManagerBase<ObjectType, CharacterObject> {
public:
    explicit CharacterObjectManager(FighterType *owner);

    virtual CharacterObject *spawn_object(CharacterObject *parent,
                                          th105::Character *credited_fighter, int action, float x,
                                          float y, signed char facing, unsigned char group,
                                          const float *params, int param_count);
    virtual void release_all();
    virtual void run_manager_callbacks();
    virtual void update_objects();
    virtual void render_group_each(signed char group);
    virtual void render_stage_projections_each();
    virtual void render_each();
    virtual void replace_opponent_each(th105::Character *old_opponent,
                                       th105::Character *new_opponent);
    virtual std::list<CharacterObject *> &objects();

    // Borrowed from the fighter that owns this manager. A spawn can give
    // hit credit to a different fighter without transferring ownership.
    FighterType *owner_fighter;
};
