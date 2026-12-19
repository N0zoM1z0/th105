#pragma once
#include "audio/IndexedSoundEvents.hpp"

#include "battle/effects/BattleEnvironment.hpp"

#include "battle/BattleManagerBase.hpp"
#include "battle/GameMode.hpp"
#include "battle/animation/PatResourceContracts.hpp"
#include "battle/fighter/FighterInputSnapshot.hpp"
#include "battle/spell/SpellData.hpp"
#include "battle/spell/SpellRuntime.hpp"
#include "battle/animation/AttackObject.hpp"
#include "characters/Character.hpp"

namespace th105 {

class Character;
struct ActorPosition;
struct CollisionAabb;
struct WorldAabb;

void __fastcall release_owned_pointer_buffer(void *buffer);

struct CInfoManagerBase;
extern CInfoManagerBase *g_info_manager;



struct FighterSequenceSlot;

struct FighterSequenceController {
    unsigned unknown_00;
    FighterSequenceSlot **slots_04;
    unsigned slot_capacity;
    unsigned head_0c;
    unsigned live_count;

    void grow_storage(unsigned additional_slots);
    void enqueue_record(const FighterSequenceSlot *record);
};

typedef char Fighter_spell_owner_layout[
    sizeof(SpellDeck) == 0x68 &&
    offsetof(Character, spell_deck) == 0x4f0 &&
    offsetof(Character, card_gauge) == 0x558 &&
    offsetof(Character, hand) == 0x55c ? 1 : -1];

bool __fastcall update_fighter_facing_from_other_x(Character *fighter);

void __fastcall clear_fighter_attack_input(CBattleManagerBase *context);
void __fastcall clear_fighter_input(CBattleManagerBase *context);
bool __fastcall is_state_13c_in_32_95(Character *fighter);
int __fastcall is_state_13c_in_96_c7(Character *fighter);
int __fastcall is_positive_y_and_state_window(Character *fighter);
float __fastcall stage_surface_height_at_x(::AnimationObject *object);
int __fastcall is_y_at_or_below_stage_surface(::AnimationObject *object);
void __fastcall prepare_collision_geometry_from_frame(void *object);

struct ActorPosition {
    unsigned char unknown_00[0xec];
    float x;
    float y;
    unsigned char unknown_f4[0x10];
    signed char facing;
};

struct CollisionAabb {
    int left;
    int top;
    int right;
    int bottom;
};


struct WorldAabb {
    float left;
    float top;
    float right;
    float bottom;
};

} // namespace th105
