#pragma once

#include "characters/FighterCommandBits.hpp"

namespace th105 {

// Names follow data/csv/reimu/spellcard.csv and storyspell.csv; docs/ACTION_IDS.md
// lists the Japanese originals.

// Skill action = 500 + 20 * slot + 5 * variant, plus a FighterSkillForm.
// Skill card 100 + 4 * variant + slot selects the variant.
enum ReimuSkillAction {
    ReimuSkillHakureiAmulet = 500,      // 236
    ReimuSkillYoukaiBuster = 505,       // 236
    ReimuSkillSpreadAmulet = 510,       // 236
    ReimuSkillKeiseijin = 520,          // 214
    ReimuSkillKeibakujin = 525,         // 214
    ReimuSkillJoochijin = 530,          // 214
    ReimuSkillAkuuketsu = 540,          // 421
    ReimuSkillFuumaAkuuketsu = 545,     // 421
    ReimuSkillSetsunaAkuuketsu = 550,   // 421
    ReimuSkillShoutenkyaku = 560,       // 623
    ReimuSkillShouchiShoutenkyaku = 565 // 623
};

// Indices into skill_levels: command slot + 4 * form, so the levels of
// one command's forms are 4 apart.
enum ReimuSkillLevel {
    ReimuLevelHakureiAmulet = 0,
    ReimuLevelKeiseijin = 1,
    ReimuLevelAkuuketsu = 2,
    ReimuLevelShoutenkyaku = 3,
    ReimuLevelYoukaiBuster = 4,
    ReimuLevelKeibakujin = 5,
    ReimuLevelFuumaAkuuketsu = 6,
    ReimuLevelShouchiShoutenkyaku = 7,
    ReimuLevelSpreadAmulet = 8,
    ReimuLevelJoochijin = 9,
    ReimuLevelSetsunaAkuuketsu = 10
};

// Spell card 200 + n is action 600 + n; add SpellAirborne for the air form.
enum ReimuSpellAction {
    ReimuSpellMusouMyouju = 600,
    ReimuSpellMusouFuuin = 601,
    ReimuSpellUnlisted202 = 602, // no card
    ReimuSpellUnlisted204 = 604, // no card
    ReimuSpellUnlisted205 = 605, // no card
    ReimuSpellHappouKibakujin = 606,
    ReimuSpellMeijuAntou = 608,
    ReimuSpellOnmyouHougyoku = 609,
    ReimuSpellOnmyouKishinGyoku = 610,
    ReimuSpellUnlisted212 = 612, // no card
    ReimuSpellTenhaFuujinkyaku = 614,
    ReimuSpellUnlisted216 = 616, // no card
    ReimuSpellMusouTensei = 619
};

// Hand record ids of the spell cards.
enum ReimuSpellCard {
    ReimuCardMusouMyouju = 200,
    ReimuCardMusouFuuin = 201,
    ReimuCardUnlisted202 = 202, // no card
    ReimuCardUnlisted204 = 204, // no card
    ReimuCardUnlisted205 = 205, // no card
    ReimuCardHappouKibakujin = 206,
    ReimuCardMeijuAntou = 208,
    ReimuCardOnmyouHougyoku = 209,
    ReimuCardOnmyouKishinGyoku = 210,
    ReimuCardUnlisted212 = 212, // no card
    ReimuCardTenhaFuujinkyaku = 214,
    ReimuCardMusouTensei = 219
};

// Story records are the spell id plus a BattleDifficulty.
enum ReimuStorySpell {
    ReimuStoryYakuyokeKigan = 0,
    ReimuStoryOdoruOnmyouDama = 4,
    ReimuStoryNijuuDaiKekkai = 8,
    ReimuStoryShinreiHouju = 12,
    ReimuStoryKyoukaiMiko = 16
};

// Actions the story controller selects for each story spell.
enum ReimuStoryAction {
    ReimuYakuyokeKiganPatternA = 710,
    ReimuYakuyokeKiganPatternB = 711,
    ReimuOdoruOnmyouDamaPattern = 720,
    ReimuNijuuDaiKekkaiPattern = 730,
    ReimuShinreiHoujuPattern = 740,
    ReimuKyoukaiMikoPattern = 760
};

// Object actions, named after the move that spawns them.
enum ReimuObjectAction {
    ReimuObjectShotB = 800,
    ReimuObjectShotC = 801,
    ReimuObjectShot2B = 807,
    ReimuObjectShot2C = 808,
    ReimuObjectHakureiAmulet = 810,
    ReimuObjectYoukaiBuster = 811,
    ReimuObjectSpreadAmulet = 812,
    ReimuObjectKeiseijin = 815,
    ReimuObjectKeibakujin = 816,
    ReimuObjectJoochijin = 817,
    ReimuObjectFuumaAkuuketsu = 821,
    ReimuObjectSetsunaAkuuketsu = 822,
    ReimuObjectShoutenkyaku = 825,
    ReimuObjectMelee = 848,
    ReimuObjectMusouMyouju = 850,
    ReimuObjectUnlistedSpell204 = 851,
    ReimuObjectOnmyouHougyoku = 852,
    ReimuObjectMusouFuuinA = 853,
    ReimuObjectUnlistedSpell202 = 854,
    ReimuObjectUnlistedSpell205 = 855,
    ReimuObjectHappouKibakujin = 856,
    ReimuObjectMeijuAntou = 858,
    ReimuObjectOnmyouKishinGyoku = 859,
    ReimuObjectMusouFuuinB = 860,
    ReimuObjectMusouMyoujuChild = 861,
    ReimuObjectUnlistedSpell216 = 866,
    ReimuStoryObjectYakuyokeKigan = 900,
    ReimuStoryObjectOdoruOnmyouDama = 901,
    ReimuStoryObjectShinreiHouju = 903,
    ReimuStoryObjectShinreiHoujuChild = 904,
    ReimuStoryObjectKyoukaiMikoA = 905,
    ReimuStoryObjectKyoukaiMikoB = 906,
    ReimuStoryObjectKyoukaiMikoC = 907,
    ReimuStoryObjectKyoukaiMikoD = 908
};

// Later stages, unselected alternates and event actions of the story patterns.
enum ReimuStoryStageAction {
    ReimuOdoruOnmyouDamaPatternB = 721,
    ReimuNijuuDaiKekkaiPatternB = 731
};

} // namespace th105
