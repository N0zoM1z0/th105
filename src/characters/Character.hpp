#pragma once

#include "battle/AttackObject.hpp"
#include "battle/FighterPhaseRenderState.hpp"
#include "battle/GameMode.hpp"
#include "battle/PatResourceContracts.hpp"
#include "battle/SpellRuntime.hpp"
#include "CharacterSpellResource.hpp"

#include <deque>
#include <map>

namespace th105 {

struct CharacterSpriteResource98 {
    DesignTextureHandle handle;
    CSprite sprite;
    ~CharacterSpriteResource98();
};

struct CharacterOwnedManager {
    virtual ~CharacterOwnedManager();
};

typedef std::map<int, PatGroup *> CharacterActionTree;

// The abstract base publishes the 24-slot table at 0x006C2BE4. CharacterEx
// overrides the shared action-state slots and starts its fields at +0x730.
class Character : public ::AttackObject {
public:
    explicit Character(const MatchSetup::Side *setup);
    virtual ~Character() = 0;

    virtual void prepare_render_transform();
    virtual void update_shared_state();
    virtual void initialize_battle_state();
    virtual void update_movement_action_state();
    virtual unsigned char handle_system_command(int command) = 0;
    virtual void dispatch_input() = 0;
    virtual unsigned char build_command_flags() = 0;
    virtual void update_cpu_action_policy() = 0;
    virtual void update_control_mode() = 0;

    int character_key_330;
    unsigned char option_334;
    unsigned char option_335;
    unsigned char reserved_336[2];
    unsigned texture_338;
    CSprite sprite_33c;
    CharacterSpriteResource98 resource_3d0;
    unsigned char reserved_468[0x88];
    CharacterSpellResources spell_data_4f0;
    short counter_558;
    signed char state_55a;
    signed char state_55b;
    std::deque<FighterSequenceSlot> sequence_55c;
    CSprite sprite_570;
    unsigned char scalar_table_604[0x20];
    unsigned char reserved_624[0x28];
    int statistic_candidate_64c;
    int post_value_650;
    unsigned char byte_654;
    unsigned char byte_655;
    unsigned char reserved_656[2];
    CharacterOwnedManager *owned_manager_658;
    std::deque<PatGroup> groups_65c;
    unsigned field_670;
    FighterPhaseRenderState phase_674;
    unsigned field_688;
    std::deque<unsigned> textures_68c;
    short word_6a0;
    unsigned char byte_6a2;
    unsigned char byte_6a3;
    float value_6a4;
    float value_6a8;
    float value_6ac;
    void *transition_link_6b0;
    unsigned char reserved_6b4[0x5c];
    std::deque<short> history_710;
    int field_724;
    int field_728;
    signed char state_72c;
};

typedef char CharacterSpriteResourceSize[sizeof(CharacterSpriteResource98) == 0x98 &&
    offsetof(CharacterSpriteResource98, sprite) == 4 ? 1 : -1];
typedef char CharacterPhaseSize[sizeof(FighterPhaseRenderState) == 0x14 ? 1 : -1];
typedef char CharacterSpellSize[sizeof(CharacterSpellResources) == 0x68 ? 1 : -1];
typedef char CharacterSize[sizeof(Character) == 0x730 ? 1 : -1];
#define TH105_CHARACTER_OFFSET(member, offset) \
    typedef char CharacterOffset_##member[offsetof(Character, member) == offset ? 1 : -1]
TH105_CHARACTER_OFFSET(character_key_330, 0x330);
TH105_CHARACTER_OFFSET(sprite_33c, 0x33c);
TH105_CHARACTER_OFFSET(resource_3d0, 0x3d0);
TH105_CHARACTER_OFFSET(spell_data_4f0, 0x4f0);
TH105_CHARACTER_OFFSET(sequence_55c, 0x55c);
TH105_CHARACTER_OFFSET(sprite_570, 0x570);
TH105_CHARACTER_OFFSET(owned_manager_658, 0x658);
TH105_CHARACTER_OFFSET(groups_65c, 0x65c);
TH105_CHARACTER_OFFSET(phase_674, 0x674);
TH105_CHARACTER_OFFSET(textures_68c, 0x68c);
TH105_CHARACTER_OFFSET(history_710, 0x710);
TH105_CHARACTER_OFFSET(state_72c, 0x72c);
#undef TH105_CHARACTER_OFFSET

} // namespace th105
