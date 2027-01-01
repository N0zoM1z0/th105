#include "CharacterObjectManager.hpp"
#include "RosterFighters.hpp"
#include "RosterObjectPools.hpp"
#include "TrackedObjectList.hpp"
#include "battle/animation/SecondaryAnimationRender.hpp"
#include "characters/tomori/Tomori.hpp"
#include "characters/tomori/TomoriObject.hpp"

void CharacterObject::update_for_manager()
{
    if (attack_state.credited_fighter->time_stop == 0 || ignores_time_stop != 0) {
        if (attack_state.hit_stop != 0) {
            --attack_state.hit_stop;
            return;
        }

        update_action();
        if (secondary_renderer)
            secondary_renderer->update_secondary();
    }
}

void CharacterObject::replace_opponent(th105::Character *old_opponent,
                                       th105::Character *new_opponent)
{
    if (attack_state.opponent == old_opponent)
        attack_state.opponent = new_opponent;
}

// The fifteen specializations compile to identical code, kept once per member.
template <typename FighterType, typename ObjectType>
void CharacterObjectManager<FighterType, ObjectType>::release_all()
{
    release_all_tracked_objects();
}

template <typename FighterType, typename ObjectType>
void CharacterObjectManager<FighterType, ObjectType>::run_manager_callbacks()
{
    invoke_each(&CharacterObject::on_manager_callback);
}

template <typename FighterType, typename ObjectType>
void CharacterObjectManager<FighterType, ObjectType>::update_objects()
{
    if (owner_fighter->attack_state.opponent->time_stop == 0)
        update_and_prune(&CharacterObject::update_for_manager);
}

template <typename FighterType, typename ObjectType>
void CharacterObjectManager<FighterType, ObjectType>::render_group_each(signed char group)
{
    invoke_each(&CharacterObject::render_group_callback, group);
}

template <typename FighterType, typename ObjectType>
void CharacterObjectManager<FighterType, ObjectType>::render_stage_projections_each()
{
    invoke_each(&CharacterObject::render_stage_projection);
}

template <typename FighterType, typename ObjectType>
void CharacterObjectManager<FighterType, ObjectType>::render_each()
{
    invoke_each(&CharacterObject::render_debug_geometry);
}

template <typename FighterType, typename ObjectType>
void CharacterObjectManager<FighterType, ObjectType>::replace_opponent_each(
    th105::Character *old_opponent, th105::Character *new_opponent)
{
    invoke_each(&CharacterObject::replace_opponent, old_opponent, new_opponent);
}

template <typename FighterType, typename ObjectType>
std::list<CharacterObject *> &CharacterObjectManager<FighterType, ObjectType>::objects()
{
    return linked_objects;
}

#define TH105_INSTANTIATE_MANAGER_RUNTIME(Fighter)                                           \
    template void CharacterObjectManager<Fighter, Fighter##Object>::release_all();           \
    template void CharacterObjectManager<Fighter, Fighter##Object>::run_manager_callbacks(); \
    template void CharacterObjectManager<Fighter, Fighter##Object>::update_objects();        \
    template void CharacterObjectManager<Fighter, Fighter##Object>::render_group_each(       \
        signed char);                                                                        \
    template void                                                                            \
    CharacterObjectManager<Fighter, Fighter##Object>::render_stage_projections_each();       \
    template void CharacterObjectManager<Fighter, Fighter##Object>::render_each();           \
    template void CharacterObjectManager<Fighter, Fighter##Object>::replace_opponent_each(   \
        th105::Character *, th105::Character *);                                             \
    template std::list<CharacterObject *> &                                                  \
    CharacterObjectManager<Fighter, Fighter##Object>::objects()

TH105_INSTANTIATE_MANAGER_RUNTIME(Reimu);
TH105_INSTANTIATE_MANAGER_RUNTIME(Marisa);
TH105_INSTANTIATE_MANAGER_RUNTIME(Sakuya);
TH105_INSTANTIATE_MANAGER_RUNTIME(Alice);
TH105_INSTANTIATE_MANAGER_RUNTIME(Patchouli);
TH105_INSTANTIATE_MANAGER_RUNTIME(Youmu);
TH105_INSTANTIATE_MANAGER_RUNTIME(Remilia);
TH105_INSTANTIATE_MANAGER_RUNTIME(Yuyuko);
TH105_INSTANTIATE_MANAGER_RUNTIME(Yukari);
TH105_INSTANTIATE_MANAGER_RUNTIME(Suika);
TH105_INSTANTIATE_MANAGER_RUNTIME(Udonge);
TH105_INSTANTIATE_MANAGER_RUNTIME(Komachi);
TH105_INSTANTIATE_MANAGER_RUNTIME(Aya);
TH105_INSTANTIATE_MANAGER_RUNTIME(Iku);
TH105_INSTANTIATE_MANAGER_RUNTIME(Tenshi);
TH105_INSTANTIATE_MANAGER_RUNTIME(Tomori);

#undef TH105_INSTANTIATE_MANAGER_RUNTIME
