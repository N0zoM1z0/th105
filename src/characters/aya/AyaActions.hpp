#pragma once

#include "characters/FighterCommandBits.hpp"

namespace th105 {

// Names follow data/csv/aya/spellcard.csv and storyspell.csv; docs/ACTION_IDS.md
// lists the Japanese originals.

// Skill action = 500 + 20 * slot + 5 * variant, plus a FighterSkillForm.
// Skill card 100 + 4 * variant + slot selects the variant.
enum AyaSkillAction {
    AyaSkillShippuusen = 500, // 236
    AyaSkillReppuusen = 505, // 236
    AyaSkillShissoufuubi = 520, // 214
    AyaSkillShissouYuubi = 525, // 214
    AyaSkillTenguNameshi = 530, // 214
    AyaSkillTenguTachiTsumuji = 540, // 2N2
    AyaSkillTenguDownburst = 545, // 2N2
    AyaSkillTenguDrum = 550, // 2N2
    AyaSkillAnyaNoTsubute = 560, // 421
    AyaSkillKamaitachiVeiling = 565 // 421
};

// Spell card 200 + n is action 600 + n; add SpellAirborne for the air form.
enum AyaSpellAction {
    AyaSpellMomijiSenpuu = 600,
    AyaSpellTensonKourin = 601,
    AyaSpellNingenKinsei = 602,
    AyaSpellTenguMacroburst = 603,
    AyaSpellTenguDouKaifuu = 605,
    AyaSpellGensouFuubi = 606,
    AyaSpellKamaitachiBailing = 611,
    AyaSpellSarutahikoGuidance = 612
};

// Hand record ids of the spell cards.
enum AyaSpellCard {
    AyaCardMomijiSenpuu = 200,
    AyaCardTensonKourin = 201,
    AyaCardNingenKinsei = 202,
    AyaCardTenguMacroburst = 203,
    AyaCardTenguDouKaifuu = 205,
    AyaCardGensouFuubi = 206,
    AyaCardKamaitachiBailing = 211,
    AyaCardSarutahikoGuidance = 212
};

// Story records are the spell id plus a BattleDifficulty.
enum AyaStorySpell {
    AyaStorySarutahikoGuidance = 0,
    AyaStoryHyouyouSen = 4,
    AyaStoryToriiTsumuji = 8,
    AyaStoryGensouFuubi = 12
};

// Actions the story controller selects for each story spell.
enum AyaStoryAction {
    AyaSarutahikoGuidancePattern = 710,
    AyaHyouyouSenPatternA = 720,
    AyaHyouyouSenPatternB = 721,
    AyaToriiTsumujiPattern = 730,
    AyaGensouFuubiPattern = 740
};

} // namespace th105
