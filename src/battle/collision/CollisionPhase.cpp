#include "Collision.hpp"
#include "CollisionResults.hpp"
#include "characters/CharacterObject.hpp"
#include "characters/CharacterObjectManager.hpp"

namespace th105 {

// 0x0046DFF0: collect each side's collision candidates, resolve object
// clashes and object hits, then every attack against the fighters.
void CBattleManagerBase::run_attack_projectile_collision_phase()
{
    int slot;
    for (slot = 0; slot < 2; ++slot) {
        fighter_hit_candidates[slot].clear();
        objects_with_hurt_boxes[slot].clear();
        object_hit_candidates[slot].clear();
        collision_healing_by_side[slot] = 0;
        collision_card_drain_by_side[slot] = 0;
    }
    for (slot = 0; slot < 2; ++slot) {
        prepare_collision_geometry_from_frame(fighters[slot]);
        fighters[slot]->defeat_state_at_collision_start = fighters[slot]->defeat_state;
        std::list<CharacterObject *>::iterator it =
            fighters[slot]->object_manager->objects().begin();
        std::list<CharacterObject *>::iterator end =
            fighters[slot]->object_manager->objects().end();
        for (; it != end; ++it) {
            int credited_side = (*it)->attack_state.credited_fighter->player_index;
            // Use the live state to admit candidates. Once prepared, they
            // participate in the object passes before the fighter-hit pass.
            int attack_box_count = (*it)->attack_state.collision_frame->local_attack_boxes.size();
            int hurt_box_count = (*it)->attack_state.collision_frame->local_hurt_boxes.size();
            if ((*it)->attack_state.bounds != 0) {
                ++attack_box_count;
                if (((*it)->attack_state.collision_frame->state_flags &
                     PatCopyAttackBoxesToHurtBoxes) != 0)
                    ++hurt_box_count;
            }
            if (attack_box_count != 0 && (*it)->attack_state.collision_result == CollisionNone &&
                (*it)->attack_state.remaining_hits > 0) {
                prepare_collision_geometry_from_frame(*it);
                fighter_hit_candidates[credited_side].push_back(*it);
                if (hurt_box_count != 0)
                    objects_with_hurt_boxes[credited_side].push_back(*it);
                object_hit_candidates[credited_side].push_back(*it);
            } else if (hurt_box_count != 0) {
                prepare_collision_geometry_from_frame(*it);
                objects_with_hurt_boxes[credited_side].push_back(*it);
                object_hit_candidates[credited_side].push_back(*it);
            }
        }
    }
    for (slot = 0; slot < 2; ++slot) {
        if (fighters[slot]->attack_state.attack_box_count != 0 &&
            fighters[slot]->attack_state.collision_result == CollisionNone &&
            fighters[slot]->attack_state.remaining_hits > 0) {
            fighter_hit_candidates[slot].push_back(fighters[slot]);
            object_hit_candidates[slot].push_back(fighters[slot]);
        }
    }
    resolve_object_clashes();
    resolve_attacks_on_objects();
    // Reflection may change credit in the object pass. The fighter pass
    // still traverses the lists partitioned at collection time.
    for (slot = 0; slot < 2; ++slot) {
        Character *other = fighters[slot]->attack_state.opponent;
        std::list< ::AttackObject *>::iterator it = fighter_hit_candidates[slot].begin();
        std::list< ::AttackObject *>::iterator end = fighter_hit_candidates[slot].end();
        for (; it != end; ++it) {
            resolve_attack_candidate_against_fighter(*it, other);
            if (((*it)->attack_state.prepared_frame->attack_flags & PatCanHitOwnSide) != 0)
                resolve_attack_candidate_against_fighter(*it, fighters[slot]);
        }
    }
    // Healing cannot revive a fighter defeated during this pass.
    // Card drain is still applied on that side.
    for (slot = 0; slot < 2; ++slot) {
        if (collision_healing_by_side[slot] != 0 && fighters[slot]->attack_state.health > 0)
            fighters[slot]->apply_collision_healing(collision_healing_by_side[slot]);
        if (collision_card_drain_by_side[slot] != 0)
            fighters[slot]->reduce_card_gauge(collision_card_drain_by_side[slot]);
    }
}

// The caller decides whether the fighter can receive healing.
void Character::apply_collision_healing(short amount)
{
    attack_state.health = attack_state.health + amount >= attack_state.max_health
                              ? attack_state.max_health
                              : attack_state.health + amount;
}

} // namespace th105
