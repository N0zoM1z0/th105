#include "Collision.hpp"
#include "characters/CharacterObject.hpp"
#include "characters/CharacterObjectManager.hpp"

namespace th105 {

void __fastcall prepare_collision_geometry_from_frame(void *object);

// 0x0046DFF0: collect each side's collision candidates, resolve object
// clashes and object hits, then every attack against the fighters.
void CBattleManagerBase::run_attack_projectile_collision_phase()
{
    int slot;
    for (slot=0;slot<2;++slot) {
        fighter_attackers[slot].clear();
        hittable_objects[slot].clear();
        object_attackers[slot].clear();
        deferred_74[slot]=0;
        deferred_7c[slot]=0;
    }
    for (slot=0;slot<2;++slot) {
        prepare_collision_geometry_from_frame(fighters[slot]);
        fighters[slot]->state_4ea=fighters[slot]->defeated;
        std::list<CharacterObject *>::iterator it=fighters[slot]->object_manager->objects().begin();
        std::list<CharacterObject *>::iterator end=fighters[slot]->object_manager->objects().end();
        for (;it!=end;++it) {
            int player=(*it)->attack_state.related_object->player_index;
            // Group A can produce fighter-hit candidates; Group B also
            // participates in the object collision passes.
            int group_a_count=(*it)->attack_state.collision_frame->group_a_collision_boxes.size();
            int group_b_count=(*it)->attack_state.collision_frame->group_b_collision_boxes.size();
            if ((*it)->attack_state.bounds!=0) {
                ++group_a_count;
                if (((*it)->attack_state.collision_frame->flags_4c & 0x1000000)!=0)
                    ++group_b_count;
            }
            if (group_a_count!=0 && (*it)->attack_state.collision_result==0 && (*it)->attack_state.remaining_hits>0) {
                prepare_collision_geometry_from_frame(*it);
                fighter_attackers[player].push_back(*it);
                if (group_b_count!=0)hittable_objects[player].push_back(*it);
                object_attackers[player].push_back(*it);
            } else if (group_b_count!=0) {
                prepare_collision_geometry_from_frame(*it);
                hittable_objects[player].push_back(*it);
                object_attackers[player].push_back(*it);
            }
        }
    }
    for (slot=0;slot<2;++slot) {
        if (fighters[slot]->attack_state.attack_box_count!=0 && fighters[slot]->attack_state.collision_result==0 && fighters[slot]->attack_state.remaining_hits>0) {
            fighter_attackers[slot].push_back(fighters[slot]);
            object_attackers[slot].push_back(fighters[slot]);
        }
    }
    resolve_object_clashes();
    resolve_attacks_on_objects();
    for (slot=0;slot<2;++slot) {
        Character *other=fighters[slot]->attack_state.opponent;
        std::list<void *>::iterator it=fighter_attackers[slot].begin();
        std::list<void *>::iterator end=fighter_attackers[slot].end();
        for (;it!=end;++it) {
            resolve_attack_candidate_against_fighter(static_cast<AttackCandidate *>(*it),other);
            if ((static_cast<AttackObject *>(*it)->attack_state.prepared_frame->flags_50 & 0x100000)!=0)
                resolve_attack_candidate_against_fighter(static_cast<AttackCandidate *>(*it),fighters[slot]);
        }
    }
    for (slot=0;slot<2;++slot) {
        if (deferred_74[slot]!=0 && fighters[slot]->attack_state.health>0)
            fighters[slot]->add_health(static_cast<short>(deferred_74[slot]));
        if (deferred_7c[slot]!=0)
            fighters[slot]->reduce_card_gauge(static_cast<short>(deferred_7c[slot]));
    }

}

// Healing gathered during the collision pass, capped at max_health.
void Character::add_health(short amount)
{
    attack_state.health = static_cast<short>(
        attack_state.health + amount >= attack_state.max_health
            ? attack_state.max_health : attack_state.health + amount);
}

} // namespace th105
