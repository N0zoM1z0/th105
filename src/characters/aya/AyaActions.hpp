#pragma once

#include "characters/FighterCommandBits.hpp"

namespace th105 {

// Names follow data/csv/aya/spellcard.csv and storyspell.csv; docs/ACTION_IDS.md
// lists the Japanese originals.

// Skill action = 500 + 20 * slot + 5 * variant, plus a FighterSkillForm.
// Skill card 100 + 4 * variant + slot selects the variant.
enum AyaSkillAction {
    AyaSkillShippuusen = 500,        // 236
    AyaSkillReppuusen = 505,         // 236
    AyaSkillSlot0Form2 = 510,        // no card
    AyaSkillShissoufuubi = 520,      // 214
    AyaSkillShissouYuubi = 525,      // 214
    AyaSkillTenguNameshi = 530,      // 214
    AyaSkillTenguTachiTsumuji = 540, // 2N2
    AyaSkillTenguDownburst = 545,    // 2N2
    AyaSkillTenguDrum = 550,         // 2N2
    AyaSkillAnyaNoTsubute = 560,     // 421
    AyaSkillKamaitachiVeiling = 565  // 421
};

// Indices into skill_levels: command slot + 4 * form, so the levels of
// one command's forms are 4 apart.
enum AyaSkillLevel {
    AyaLevelShippuusen = 0,
    AyaLevelShissoufuubi = 1,
    AyaLevelTenguTachiTsumuji = 2,
    AyaLevelAnyaNoTsubute = 3,
    AyaLevelReppuusen = 4,
    AyaLevelShissouYuubi = 5,
    AyaLevelTenguDownburst = 6,
    AyaLevelKamaitachiVeiling = 7,
    AyaLevelSlot0Form2 = 8, // no card name established
    AyaLevelTenguNameshi = 9,
    AyaLevelTenguDrum = 10
};

// Spell card 200 + n is action 600 + n; add SpellAirborne for the air form.
enum AyaSpellAction {
    AyaSpellMomijiSenpuu = 600,
    AyaSpellTensonKourin = 601,
    AyaSpellNingenKinsei = 602,
    AyaSpellTenguMacroburst = 603,
    AyaSpellUnlisted204 = 604, // no card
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

// Object actions, named after the move that spawns them.
enum AyaObjectAction {
    AyaObjectShotB = 800,
    AyaObjectShotC = 801,
    AyaObjectShot6C = 804,
    AyaObjectShot2B = 807,
    AyaObjectShippuusen = 810,
    AyaObjectReppuusen = 811,
    AyaObjectUnlistedSkill = 812,
    AyaObjectShissoufuubi = 815,
    AyaObjectShissouYuubi = 816,
    AyaObjectTenguNameshi = 817,
    AyaObjectTenguTachiTsumuji = 820,
    AyaObjectTenguDownburst = 821,
    AyaObjectTenguDrum = 822,
    AyaObjectAnyaNoTsubute = 825,
    AyaObjectKamaitachiVeiling = 826,
    AyaObjectMomijiSenpuu = 850,
    AyaObjectTensonKourin = 851,
    AyaObjectNingenKinsei = 852,
    AyaObjectTenguMacroburst = 853,
    AyaObjectUnlistedSpell204 = 854,
    AyaObjectTenguDouKaifuu = 855,
    AyaObjectGensouFuubi = 856,
    AyaObjectKamaitachiBailing = 861,
    AyaObjectSarutahikoGuidance = 862,
    AyaStoryObjectSarutahikoGuidance = 900,
    AyaStoryObjectHyouyouSen = 901,
    AyaStoryObjectToriiTsumuji = 902,
    AyaStoryObjectGensouFuubi = 903,
    AyaObjectTenguDrumEffect = 990,
    AyaStoryObjectDownburst = 997
};

// Later stages, unselected alternates and event actions of the story patterns.
enum AyaStoryStageAction { AyaStoryDownburst = 791 };

// Scenario commands only this fighter's handler implements.
enum AyaStoryCommand { AyaStoryCommandDownburst = 52, AyaStoryCommandWaitDownburst = 53 };

} // namespace th105
