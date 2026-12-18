#pragma once
#include <stddef.h>

namespace th105 {
class Character;
struct RoundPostVirtual;

// Shared current-target owner prefix used by the continue menu and round reset.
struct ContinueOwnerRuntimeView {
    virtual void slot00(); virtual void slot04(); virtual void slot08(); virtual void slot0c();
    virtual void slot10(); virtual void slot14(); virtual void slot18(); virtual void slot1c();
    virtual void slot20(); virtual void slot24(); virtual void slot28(); virtual void slot2c();
    virtual void slot30(); virtual void dispatch34(int);
    unsigned frame;
    int field_08;
    Character *fighter_0c;
    Character *fighter_10;
    unsigned char reserved_14[0x70];
    int end_pending;
    int phase_88;
    RoundPostVirtual *post;
    unsigned char reserved_90[0x10];
    int remaining_continues;
    unsigned char active;
    void reset_battle_round_471180();
};
typedef char ContinueOwner_pending_offset[offsetof(ContinueOwnerRuntimeView,end_pending)==0x84?1:-1];
typedef char ContinueOwner_remaining_offset[offsetof(ContinueOwnerRuntimeView,remaining_continues)==0xa0?1:-1];
typedef char ContinueOwner_active_offset[offsetof(ContinueOwnerRuntimeView,active)==0xa4?1:-1];
} // namespace th105
