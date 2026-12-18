#include "battle/BattleSetup.hpp"
#include "battle/collision/Collision.hpp"
#include "characters/RosterFighters.hpp"

#include <new>

namespace th105 {

int BattleSlotState::create_fighter_for_slot(
    int slot,
    const MatchSetup::Side *setup)
{
    Character *fighter = 0;

    switch (setup->character_key_00) {
    case 0: {
        fighter = new Reimu(setup);
        break;
    }
    case 1: {
        fighter = new Marisa(setup);
        break;
    }
    case 2: {
        fighter = new Sakuya(setup);
        break;
    }
    case 5: {
        fighter = new Youmu(setup);
        break;
    }
    case 3: {
        fighter = new Alice(setup);
        break;
    }
    case 4: {
        fighter = new Patchouli(setup);
        break;
    }
    case 6: {
        fighter = new Remilia(setup);
        break;
    }
    case 7: {
        fighter = new Yuyuko(setup);
        break;
    }
    case 8: {
        fighter = new Yukari(setup);
        break;
    }
    case 9: {
        fighter = new Suika(setup);
        break;
    }
    case 11: {
        fighter = new Aya(setup);
        break;
    }
    case 10: {
        fighter = new Udonge(setup);
        break;
    }
    case 12: {
        fighter = new Komachi(setup);
        break;
    }
    case 13: {
        fighter = new Iku(setup);
        break;
    }
    case 14: {
        fighter = new Tenshi(setup);
        break;
    }
    }

    reinterpret_cast<Character *>(fighter)->initialize_fighter_spell_resources();
    slot_characters[slot] = fighter;
    return slot;
}

} // namespace th105
