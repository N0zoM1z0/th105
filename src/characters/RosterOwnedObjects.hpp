#pragma once

#include "battle/collision/CollisionList.hpp"
#include "engine/CriticalSectionWrapper.hpp"

#include <list>
#include <stddef.h>
#include <vector>


class CharacterObject;
class Reimu;
class Marisa;
class Sakuya;
class Alice;
class Patchouli;
class Youmu;
class Remilia;
class Yuyuko;
class Yukari;
class Suika;
class Udonge;
class Komachi;
class Aya;
class Iku;
class Tenshi;
class ReimuObject;
class MarisaObject;
class SakuyaObject;
class AliceObject;
class PatchouliObject;
class YoumuObject;
class RemiliaObject;
class YuyukoObject;
class YukariObject;
class SuikaObject;
class UdongeObject;
class KomachiObject;
class AyaObject;
class IkuObject;
class TenshiObject;

namespace th105 {
class Character;

// Every roster-owned object exposes this prefix to its manager.  The complete
// allocation span is character-specific (Alice is 0x38c; the others are
// 0x388), so this view deliberately stops after the observed handle token.
struct RosterOwnedObjectPrefix338 {
    unsigned char unknown_000[0x334];
    unsigned pool_handle;
};

typedef char CheckRosterOwnedObjectHandleTokenOffset[
    offsetof(RosterOwnedObjectPrefix338, pool_handle) == 0x334 ? 1 : -1];
typedef char CheckRosterOwnedObjectPrefixSize[
    sizeof(RosterOwnedObjectPrefix338) == 0x338 ? 1 : -1];

// Common VC8 checked-container layout observed in every one of the fifteen
// normalized 519-byte pool acquire functions.  The first dword in each
// container is the checked-iterator proxy/allocator base.
typedef std::vector<unsigned> CheckedUnsignedVector16;
typedef std::list<unsigned> CheckedUnsignedList12;

template <typename ObjectType>
struct CharacterObjectPoolStorageT {
    unsigned proxy_or_base;
    std::vector<ObjectType *> slots_04;
    CheckedUnsignedVector16 generations;
    CheckedUnsignedList12 free_slots;
    unsigned generation_counter;
    CriticalSectionWrapper lock_34;

    void release_handle(unsigned handle_token);
};

typedef CharacterObjectPoolStorageT<RosterOwnedObjectPrefix338>
    CharacterObjectPoolStorage;
typedef CharacterObjectPoolStorageT< ::SakuyaObject>
    SakuyaObjectPoolStorage;

typedef char CheckCharacterObjectPoolStorageSize[
    sizeof(CharacterObjectPoolStorage) == 0x50 ? 1 : -1];
typedef char CheckCharacterObjectPoolGenerationCounterOffset[
    offsetof(CharacterObjectPoolStorage, generation_counter) == 0x30 ? 1 : -1];
typedef char CheckCharacterObjectPoolLockOffset[
    offsetof(CharacterObjectPoolStorage, lock_34) == 0x34 ? 1 : -1];

struct RosterObjectManagerBase {
    void *manager_vtable;
    CharacterObjectPoolStorage pool_04;
    std::list<CharacterObject *> linked_objects;
};

typedef char CheckRosterObjectManagerBaseSize[
    sizeof(RosterObjectManagerBase) == 0x60 ? 1 : -1];

#define TH105_DECLARE_ROSTER_OBJECT_MANAGER(FighterName)                      \
    typedef CharacterObjectPoolStorageT< ::FighterName##Object>               \
        FighterName##ObjectPoolStorage;                                       \
    struct FighterName##ObjectPool {                                          \
        FighterName##ObjectPoolStorage storage_00;                            \
        ::FighterName##Object *acquire(unsigned *handle_token);                \
    };                                                                        \
    struct FighterName##ObjectManagerBase {                                   \
        void *manager_vtable;                                              \
        FighterName##ObjectPool pool_04;                                      \
        CollisionList linked_objects;                                     \
        ::FighterName##Object *acquire_and_link_object();                     \
        void preallocate_object_pool(unsigned target_count);                 \
    };                                                                        \
    struct FighterName##ObjectManager {                                       \
        void *interface_vtable;                                            \
        FighterName##ObjectManagerBase base_04;                               \
        ::FighterName *owner_64;                                              \
        ::FighterName##Object *spawn_object(                                  \
            ::FighterName##Object *parent,                                    \
            ::FighterName##Object *related,                                   \
            int action_id, float x, float y, signed char facing,              \
            unsigned char draw_layer, const unsigned *copied_words,            \
            int copied_word_count);                                           \
    };                                                                        \
    typedef char Check##FighterName##ObjectManagerBaseSize[                   \
        sizeof(FighterName##ObjectManagerBase) == 0x60 ? 1 : -1];             \
    typedef char Check##FighterName##ObjectManagerSize[                       \
        sizeof(FighterName##ObjectManager) == 0x68 ? 1 : -1]

TH105_DECLARE_ROSTER_OBJECT_MANAGER(Reimu);
TH105_DECLARE_ROSTER_OBJECT_MANAGER(Marisa);
TH105_DECLARE_ROSTER_OBJECT_MANAGER(Alice);
TH105_DECLARE_ROSTER_OBJECT_MANAGER(Patchouli);
TH105_DECLARE_ROSTER_OBJECT_MANAGER(Youmu);
TH105_DECLARE_ROSTER_OBJECT_MANAGER(Remilia);
TH105_DECLARE_ROSTER_OBJECT_MANAGER(Yuyuko);
TH105_DECLARE_ROSTER_OBJECT_MANAGER(Yukari);
TH105_DECLARE_ROSTER_OBJECT_MANAGER(Suika);
TH105_DECLARE_ROSTER_OBJECT_MANAGER(Udonge);
TH105_DECLARE_ROSTER_OBJECT_MANAGER(Komachi);
TH105_DECLARE_ROSTER_OBJECT_MANAGER(Aya);
TH105_DECLARE_ROSTER_OBJECT_MANAGER(Iku);
TH105_DECLARE_ROSTER_OBJECT_MANAGER(Tenshi);

#undef TH105_DECLARE_ROSTER_OBJECT_MANAGER

} // namespace th105
