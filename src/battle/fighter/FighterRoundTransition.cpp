#include "battle/collision/Collision.hpp"
#include "battle/fighter/FighterRoundTransition.hpp"

namespace th105 {

void __fastcall reset_fighter_round_counters(Character *fighter)
{
    fighter->max_spirit = FullSpiritCapacity;
    fighter->spirit = FullSpiritCapacity;
    fighter->spirit_regen_delay = 0;
    fighter->orb_repair_progress = 0;
    fighter->spell_overlay_ticks = 0;
}

} // namespace th105
