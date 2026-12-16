#pragma once

#include "Character.hpp"

namespace th105 {

// Shared fighter state ends at +0x7A4; roster-specific state follows it.
class CharacterEx : public Character {
public:
    explicit CharacterEx(const MatchSetup::Side *setup) : Character(setup) {}
    virtual ~CharacterEx();

    virtual void update_shared_state();
    virtual void initialize_battle_state();
    virtual unsigned char handle_system_command(int command);
    virtual unsigned char build_command_flags();
    virtual unsigned char handle_character_event(int event_code) = 0; // +0x60

    short word_730;
    short word_732;
    short word_734;
    short word_736;
    short word_738;
    unsigned char reserved_73a[2];
    float float_73c;
    float float_740;
    float float_744;
    float float_748;
    float float_74c;
    unsigned char bytes_750[11];
    unsigned char reserved_75b;
    unsigned dword_75c;
    unsigned dword_760;
    unsigned short word_764;
    unsigned short word_766;
    unsigned short word_768;
    unsigned short word_76a;
    unsigned short word_76c;
    unsigned short word_76e;
    unsigned short word_770;
    unsigned short word_772;
    unsigned short word_774;
    short flag_776;
    float motion_x_778;
    float motion_y_77c;
    float policy_x_780;
    float policy_y_784;
    float policy_scale_788;
    unsigned dword_78c;
    unsigned dword_790;
    unsigned dword_794;
    unsigned dword_798;
    unsigned short word_79c;
    unsigned char reserved_79e[2];
    short word_7a0;
    short word_7a2;
};

typedef char CharacterExSize[sizeof(CharacterEx) == 0x7a4 ? 1 : -1];
typedef char CharacterExFirstField[offsetof(CharacterEx, word_730) == 0x730 ? 1 : -1];
typedef char CharacterExMotionOffset[offsetof(CharacterEx, motion_x_778) == 0x778 ? 1 : -1];
typedef char CharacterExLastWord[offsetof(CharacterEx, word_7a2) == 0x7a2 ? 1 : -1];

} // namespace th105
