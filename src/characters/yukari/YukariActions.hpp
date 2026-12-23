#pragma once

#include "characters/FighterCommandBits.hpp"

namespace th105 {

// Names follow data/csv/yukari/spellcard.csv and storyspell.csv; docs/ACTION_IDS.md
// lists the Japanese originals.

// Skill action = 500 + 20 * slot + 5 * variant, plus a FighterSkillForm.
// Skill card 100 + 4 * variant + slot selects the variant.
enum YukariSkillAction {
    YukariSkillTamatebako = 500,               // 236
    YukariSkillItarutokoroSeizan = 505,        // 236
    YukariSkillMiwakuNoEsa = 510,              // 236
    YukariSkillZenjiYouchou = 520,             // 623
    YukariSkillGensouManjiGasa = 525,          // 623
    YukariSkillChinsekiSouryuu = 540,          // ?
    YukariSkillMatterAntimatterUniverse = 545, // ?
    YukariSkillGensouKyousouAna = 560,         // 421
    YukariSkillNikutaiBunkaiKi = 565           // 421
};

// Indices into skill_levels: command slot + 4 * form, so the levels of
// one command's forms are 4 apart.
enum YukariSkillLevel {
    YukariLevelTamatebako = 0,
    YukariLevelZenjiYouchou = 1,
    YukariLevelChinsekiSouryuu = 2,
    YukariLevelGensouKyousouAna = 3,
    YukariLevelItarutokoroSeizan = 4,
    YukariLevelGensouManjiGasa = 5,
    YukariLevelMatterAntimatterUniverse = 6,
    YukariLevelNikutaiBunkaiKi = 7,
    YukariLevelMiwakuNoEsa = 8,
    YukariLevelSlot3Form2 = 11 // no card name established
};

// Spell card 200 + n is action 600 + n; add SpellAirborne for the air form.
enum YukariSpellAction {
    YukariSpellShijuuKekkai = 600,
    YukariSpellRanYakumo = 601,
    YukariSpellDimensionBoundary = 602,
    YukariSpellCharmingShijuuKekkai = 603,
    YukariSpellChen = 604,
    YukariSpellKyakkanKekkai = 605,
    YukariSpellHikouchuuNest = 606,
    YukariSpellAddictiveBait = 607,
    YukariSpellAbandonedStation = 615
};

// Hand record ids of the spell cards.
enum YukariSpellCard {
    YukariCardShijuuKekkai = 200,
    YukariCardRanYakumo = 201,
    YukariCardDimensionBoundary = 202,
    YukariCardCharmingShijuuKekkai = 203,
    YukariCardChen = 204,
    YukariCardKyakkanKekkai = 205,
    YukariCardHikouchuuNest = 206,
    YukariCardAddictiveBait = 207,
    YukariCardAbandonedStation = 215
};

// Story records are the spell id plus a BattleDifficulty.
enum YukariStorySpell {
    YukariStoryDopplerEffect = 0,
    YukariStorySplitEverything = 4,
    YukariStoryHikouchuuNest = 8,
    YukariStoryFrenziedFlyer = 12,
    YukariStoryYakumoNest = 16
};

// Actions the story controller selects for each story spell.
enum YukariStoryAction {
    YukariDopplerEffectPattern = 710,
    YukariSplitEverythingPatternA = 720,
    YukariSplitEverythingPatternB = 721,
    YukariHikouchuuNestPattern = 730,
    YukariFrenziedFlyerPattern = 740,
    YukariYakumoNestPattern = 771
};

// Object actions, named after the move that spawns them.
enum YukariObjectAction {
    YukariObjectShotB = 800,
    YukariObjectShotC = 801,
    YukariObjectZenjiYouchouA = 802,
    YukariObjectTamatebako = 810,
    YukariObjectItarutokoroSeizan = 811,
    YukariObjectMiwakuNoEsa = 812,
    YukariObjectZenjiYouchouB = 815,
    YukariObjectGensouManjiGasa = 816,
    YukariObjectGensouKyousouAna = 825,
    YukariObjectNikutaiBunkaiKi = 826,
    YukariObjectMelee = 848,
    YukariObjectFightergrounddashback = 849,
    YukariObjectShijuuKekkai = 850,
    YukariObjectRanYakumo = 851,
    YukariObjectDimensionBoundary = 852,
    YukariObjectCharmingShijuuKekkai = 853,
    YukariObjectChen = 854,
    YukariObjectKyakkanKekkai = 855,
    YukariObjectHikouchuuNest = 856,
    YukariObjectAddictiveBait = 857,
    YukariObjectAbandonedStation = 865,
    YukariStoryObjectEntrance = 899,
    YukariStoryObjectDopplerEffect = 900,
    YukariStoryObjectSplitEverything = 910,
    YukariObjectRecovery = 981
};

// Later stages, unselected alternates and event actions of the story patterns.
enum YukariStoryStageAction { YukariStoryEventVolley = 794 };

// Scenario commands only this fighter's handler implements.
enum YukariStoryCommand {
    YukariStoryCommandSunny = 104,
    YukariStoryCommandVolley = 155,
    YukariStoryCommandWaitVolley = 156
};

} // namespace th105
