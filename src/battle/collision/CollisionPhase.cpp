// Target-backed runtime prefixes; these do not recover complete original classes.
#include "battle/animation/PatResourceContracts.hpp"
#include <list>
#include <vector>
#include <stddef.h>

namespace th105 {
void __fastcall prepare_collision_geometry_from_frame(void *object);
struct PhaseFighter;
struct PhaseObject {
    unsigned char unknown_000[0x158];
    PatRecord88 *collision_frame;
    unsigned char unknown_15c[0x10];
    PhaseFighter *related_object;
    unsigned char unknown_170[0x10];
    int collision_result;
    signed char remaining_hits;
    unsigned char unknown_185[0x0f];
    void *extension_194;
    unsigned char unknown_198[0x0c];
    PatRecord88 *prepared_frame;
};
struct PhaseManager {
    virtual void slot_00(); virtual void slot_04();
    virtual void slot_08(); virtual void slot_0c();
    virtual void slot_10(); virtual void slot_14();
    virtual void slot_18(); virtual void slot_1c();
    virtual void slot_20();
    virtual std::list<PhaseObject *> *collision_objects_24();
};
struct PhaseFighter {
    unsigned char unknown_000[0x170];
    PhaseFighter *opponent;
    short health, max_health;
    unsigned char unknown_178[8];
    int collision_result;
    signed char remaining_hits;
    unsigned char unknown_185[0x2a];
    unsigned char attack_box_count;
    unsigned char unknown_1b0[0x184];
    signed char player_index;
    unsigned char unknown_335[0x1b4];
    unsigned char state_4e9, state_4ea;
    unsigned char unknown_4eb[0x16d];
    PhaseManager *object_manager;
    void reduce_card_gauge(short amount);
    void add_health(short amount);
};
struct CollisionPhase {
    unsigned char unknown_00[0x0c];
    PhaseFighter *fighters[2];
    unsigned char unknown_14[0x18];
    std::list<void *> fighter_attackers[2], hittable_objects[2], object_attackers[2];
    int deferred_74[2], deferred_7c[2];
    void run_attack_projectile_collision_phase();
    void resolve_object_clashes();
    void resolve_attacks_on_objects();
    void resolve_attack_candidate_against_fighter(void *candidate, PhaseFighter *fighter);
};
typedef char CheckCollisionPhaseSize[sizeof(CollisionPhase) == 0x84 ? 1 : -1];
typedef char CheckCollisionFamily0Offset[offsetof(CollisionPhase, fighter_attackers) == 0x2c ? 1 : -1];
typedef char CheckCollisionFamily1Offset[offsetof(CollisionPhase, hittable_objects) == 0x44 ? 1 : -1];
typedef char CheckCollisionFamily2Offset[offsetof(CollisionPhase, object_attackers) == 0x5c ? 1 : -1];
typedef char CheckDeferredOffset[offsetof(CollisionPhase, deferred_74) == 0x74 ? 1 : -1];
typedef char CheckManagerOffset[offsetof(PhaseFighter, object_manager) == 0x658 ? 1 : -1];
typedef char CheckFighterPlayerOffset[offsetof(PhaseFighter, player_index) == 0x334 ? 1 : -1];
typedef char CheckFighterStateOffset[offsetof(PhaseFighter, state_4e9) == 0x4e9 ? 1 : -1];
typedef char CheckActorOwnerOffset[offsetof(PhaseObject, related_object) == 0x16c ? 1 : -1];
typedef char CheckActorExtensionOffset[offsetof(PhaseObject, extension_194) == 0x194 ? 1 : -1];
typedef char CheckPreparedFrameOffset[offsetof(PhaseObject, prepared_frame) == 0x1a4 ? 1 : -1];

void CollisionPhase::run_attack_projectile_collision_phase()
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
        fighters[slot]->state_4ea=fighters[slot]->state_4e9;
        std::list<PhaseObject *>::iterator it= fighters[slot]->object_manager->collision_objects_24()->begin();
        std::list<PhaseObject *>::iterator end=fighters[slot]->object_manager->collision_objects_24()->end();
        for (;it!=end;++it) {
            int player=(*it)->related_object->player_index;
            // Group A can produce fighter-hit candidates; Group B also
            // participates in the object collision passes.
            int group_a_count=(*it)->collision_frame->group_a_collision_boxes.size();
            int group_b_count=(*it)->collision_frame->group_b_collision_boxes.size();
            if ((*it)->extension_194!=0) {
                ++group_a_count;
                if (((*it)->collision_frame->flags_4c & 0x1000000)!=0)
                    ++group_b_count;
            }
            if (group_a_count!=0 && (*it)->collision_result==0 && (*it)->remaining_hits>0) {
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
        if (fighters[slot]->attack_box_count!=0 && fighters[slot]->collision_result==0 && fighters[slot]->remaining_hits>0) {
            fighter_attackers[slot].push_back(fighters[slot]);
            object_attackers[slot].push_back(fighters[slot]);
        }
    }
    resolve_object_clashes();
    resolve_attacks_on_objects();
    for (slot=0;slot<2;++slot) {
        PhaseFighter *other=fighters[slot]->opponent;
        std::list<void *>::iterator it=fighter_attackers[slot].begin();
        std::list<void *>::iterator end=fighter_attackers[slot].end();
        for (;it!=end;++it) {
            resolve_attack_candidate_against_fighter(*it,other);
            if ((static_cast<PhaseObject *>(*it)->prepared_frame->flags_50 & 0x100000)!=0)
                resolve_attack_candidate_against_fighter(*it,fighters[slot]);
        }
    }
    for (slot=0;slot<2;++slot) {
        if (deferred_74[slot]!=0 && fighters[slot]->health>0)
            fighters[slot]->add_health(static_cast<short>(deferred_74[slot]));
        if (deferred_7c[slot]!=0)
            fighters[slot]->reduce_card_gauge(static_cast<short>(deferred_7c[slot]));
    }

}

void PhaseFighter::add_health(short amount)
{
    health = static_cast<short>(
        health + amount >= max_health ? max_health : health + amount);
}
} // namespace th105
