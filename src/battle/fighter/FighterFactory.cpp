#include "characters/CharacterIds.hpp"
#include "FighterRoster.hpp"
#include "battle/collision/Collision.hpp"
#include "characters/RosterFighters.hpp"
#include "characters/tomori/Tomori.hpp"

#include <new>

namespace th105 {

int FighterRoster::create_fighter_for_slot(int slot, const MatchSetup::Side *setup)
{
    Character *fighter = 0;

    switch (setup->character_key) {
    case CharacterReimu: {
        fighter = new Reimu(setup);
        break;
    }
    case CharacterMarisa: {
        fighter = new Marisa(setup);
        break;
    }
    case CharacterSakuya: {
        fighter = new Sakuya(setup);
        break;
    }
    case CharacterYoumu: {
        fighter = new Youmu(setup);
        break;
    }
    case CharacterAlice: {
        fighter = new Alice(setup);
        break;
    }
    case CharacterPatchouli: {
        fighter = new Patchouli(setup);
        break;
    }
    case CharacterRemilia: {
        fighter = new Remilia(setup);
        break;
    }
    case CharacterYuyuko: {
        fighter = new Yuyuko(setup);
        break;
    }
    case CharacterYukari: {
        fighter = new Yukari(setup);
        break;
    }
    case CharacterSuika: {
        fighter = new Suika(setup);
        break;
    }
    case CharacterAya: {
        fighter = new Aya(setup);
        break;
    }
    case CharacterUdonge: {
        fighter = new Udonge(setup);
        break;
    }
    case CharacterKomachi: {
        fighter = new Komachi(setup);
        break;
    }
    case CharacterIku: {
        fighter = new Iku(setup);
        break;
    }
    case CharacterTenshi: {
        fighter = new Tenshi(setup);
        break;
    }
    case CharacterTomori: {
        fighter = new Tomori(setup);
        break;
    }
    }

    fighter->initialize_fighter_spell_resources();
    owned_slots[slot] = fighter;
    return slot;
}

} // namespace th105
