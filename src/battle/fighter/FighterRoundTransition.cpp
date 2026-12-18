#include "battle/collision/Collision.hpp"

namespace th105 {

namespace {
short &fighter_short_at(Character *fighter, unsigned offset)
{
    return *reinterpret_cast<short *>(
        reinterpret_cast<unsigned char *>(fighter) + offset);
}
}

void __fastcall reset_fighter_round_counters(Character *fighter)
{
    fighter->max_spirit = 1000;
    fighter->spirit = 1000;
    fighter->spirit_regen_delay = 0;
    fighter_short_at(fighter, 0x488) = 0;
    fighter_short_at(fighter, 0x6a0) = 0;
}

} // namespace th105
