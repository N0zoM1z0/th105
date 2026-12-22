#pragma once

#include "characters/FighterCommandBits.hpp"

namespace th105 {

// Names follow data/csv/iku/spellcard.csv and storyspell.csv; docs/ACTION_IDS.md
// lists the Japanese originals.

// Skill action = 500 + 20 * slot + 5 * variant, plus a FighterSkillForm.
// Skill card 100 + 4 * variant + slot selects the variant.
enum IkuSkillAction {
    IkuSkillRyuugyoStrike = 500, // 236
    IkuSkillRyuujinStrike = 505, // 236
    IkuSkillHagoromoWater = 520, // 623
    IkuSkillHagoromoWind = 525, // 623
    IkuSkillRyuugyoWrath = 540, // 2N2
    IkuSkillRyuujinWrath = 545, // 2N2
    IkuSkillStaticHomingBullet = 560, // 214
    IkuSkillRyuujinLightning = 565, // 214
    IkuSkillDragonEye = 570 // 214
};

// Spell card 200 + n is action 600 + n; add SpellAirborne for the air form.
enum IkuSpellAction {
    IkuSpellRaikoDan = 600,
    IkuSpellRyuugyoDrill = 601,
    IkuSpellElekiRyuuguu = 602,
    IkuSpellKouryuuBreath = 603,
    IkuSpellThunderFishSwarm = 606,
    IkuSpellHagoromoSky = 607,
    IkuSpellThunderThornfish = 609,
    IkuSpellRyuuguuMessengerSwarm = 610
};

// Hand record ids of the spell cards.
enum IkuSpellCard {
    IkuCardRaikoDan = 200,
    IkuCardRyuugyoDrill = 201,
    IkuCardElekiRyuuguu = 202,
    IkuCardKouryuuBreath = 203,
    IkuCardThunderFishSwarm = 206,
    IkuCardHagoromoSky = 207,
    IkuCardThunderThornfish = 209,
    IkuCardRyuuguuMessengerSwarm = 210
};

// Story records are the spell id plus a BattleDifficulty.
enum IkuStorySpell {
    IkuStoryDragonEyes = 0,
    IkuStoryKaminariHome = 4,
    IkuStoryThunderThornfish = 8,
    IkuStoryThunderGarden = 12
};

// Actions the story controller selects for each story spell.
enum IkuStoryAction {
    IkuDragonEyesPattern = 710,
    IkuKaminariHomePattern = 720,
    IkuThunderThornfishPattern = 730,
    IkuThunderGardenPattern = 740
};

} // namespace th105
