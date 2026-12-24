#pragma once

#include "characters/FighterCommandBits.hpp"

namespace th105 {

// Names follow data/csv/sakuya/spellcard.csv and storyspell.csv; docs/ACTION_IDS.md
// lists the Japanese originals.

// Skill action = 500 + 20 * slot + 5 * variant, plus a FighterSkillForm.
// Skill card 100 + 4 * variant + slot selects the variant.
enum SakuyaSkillAction {
    SakuyaSkillCloseUpMagic = 500,        // 623
    SakuyaSkillPropellingSilver = 505,    // 623
    SakuyaSkillBounceNoBounce = 520,      // 214
    SakuyaSkillSquareRicochet = 525,      // 214
    SakuyaSkillMagicStarSword = 540,      // 236
    SakuyaSkillRikenNoKen = 545,          // 236
    SakuyaSkillVanishingEverything = 560, // 2N2
    SakuyaSkillPerfectMaid = 565          // 2N2
};

// Indices into skill_levels: command slot + 4 * form, so the levels of
// one command's forms are 4 apart.
enum SakuyaSkillLevel {
    SakuyaLevelCloseUpMagic = 0,
    SakuyaLevelBounceNoBounce = 1,
    SakuyaLevelMagicStarSword = 2,
    SakuyaLevelVanishingEverything = 3,
    SakuyaLevelPropellingSilver = 4,
    SakuyaLevelSquareRicochet = 5,
    SakuyaLevelRikenNoKen = 6,
    SakuyaLevelPerfectMaid = 7,
    SakuyaLevelSlot0Form2 = 8 // no card name established
};

// Spell card 200 + n is action 600 + n; add SpellAirborne for the air form.
enum SakuyaSpellAction {
    SakuyaSpellKillingDoll = 600,
    SakuyaSpellPrivateSquare = 601,
    SakuyaSpellInscribeRedSoul = 602,
    SakuyaSpellNightMistMurderer = 603,
    SakuyaSpellSakuyasWorld = 604,
    SakuyaSpellSoulSculpture = 605,
    SakuyaSpellSilverBound = 606,
    SakuyaSpellEternalMeek = 607,
    SakuyaSpellLuminesRicochet = 608,
    SakuyaSpellStopwatch = 609,
    SakuyaSpellUnlisted210 = 610, // no card
    SakuyaSpellUnlisted211 = 611, // no card
    SakuyaSpellUnlisted212 = 612, // no card
    SakuyaSpellUnlisted213 = 613, // no card
    SakuyaSpellUnlisted215 = 615  // no card
};

// Hand record ids of the spell cards.
enum SakuyaSpellCard {
    SakuyaCardKillingDoll = 200,
    SakuyaCardPrivateSquare = 201,
    SakuyaCardInscribeRedSoul = 202,
    SakuyaCardNightMistMurderer = 203,
    SakuyaCardSakuyasWorld = 204,
    SakuyaCardSoulSculpture = 205,
    SakuyaCardSilverBound = 206,
    SakuyaCardEternalMeek = 207,
    SakuyaCardLuminesRicochet = 208,
    SakuyaCardStopwatch = 209
};

// Story records are the spell id plus a BattleDifficulty.
enum SakuyaStorySpell {
    SakuyaStorySilverBound = 0,
    SakuyaStoryStopwatch = 4,
    SakuyaStoryMyKnifeRecursion = 8,
    SakuyaStorySilverAcute360 = 12
};

// Actions the story controller selects for each story spell.
enum SakuyaStoryAction {
    SakuyaSilverBoundPatternA = 710,
    SakuyaSilverBoundPatternB = 711,
    SakuyaStopwatchPatternA = 720,
    SakuyaStopwatchPatternB = 721,
    SakuyaMyKnifeRecursionPattern = 730,
    SakuyaSilverAcute360Pattern = 740
};

// Object actions, named after the move that spawns them.
enum SakuyaObjectAction {
    SakuyaObjectShot6B = 800,
    SakuyaObjectShotCA = 801,
    SakuyaObjectShot2C = 802,
    SakuyaObjectShotCB = 803,
    SakuyaObjectCloseUpMagicChild = 805,
    SakuyaObjectUnlistedSkill = 807,
    SakuyaObjectVanishingEverythingA = 808,
    SakuyaObjectCloseUpMagic = 810,
    SakuyaObjectBounceNoBounce = 811,
    SakuyaObjectMagicStarSword = 812,
    SakuyaObjectVanishingEverythingB = 813,
    SakuyaObjectPropellingSilver = 815,
    SakuyaObjectSquareRicochet = 816,
    SakuyaObjectRikenNoKen = 817,
    SakuyaObjectPerfectMaidA = 818,
    SakuyaObjectPerfectMaidB = 824,
    SakuyaObjectMelee = 849,
    SakuyaObjectKillingDoll = 850,
    SakuyaObjectInscribeRedSoul = 852,
    SakuyaObjectNightMistMurderer = 853,
    SakuyaObjectSoulSculpture = 855,
    SakuyaObjectSilverBound = 856,
    SakuyaObjectEternalMeek = 857,
    SakuyaObjectLuminesRicochet = 858,
    SakuyaObjectStopwatch = 859,
    SakuyaStoryObjectSilverBound = 900,
    SakuyaStoryObjectStopwatch = 901
};

// Later stages, unselected alternates and event actions of the story patterns.
enum SakuyaStoryStageAction { SakuyaStopwatchPatternC = 722 };

} // namespace th105
