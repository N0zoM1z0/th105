#pragma once

#include "characters/FighterCommandBits.hpp"

namespace th105 {

// Names follow data/csv/alice/spellcard.csv and storyspell.csv; docs/ACTION_IDS.md
// lists the Japanese originals.

// Skill action = 500 + 20 * slot + 5 * variant, plus a FighterSkillForm.
// Skill card 100 + 4 * variant + slot selects the variant.
enum AliceSkillAction {
    AliceSkillNingyouSousou = 500,     // 236
    AliceSkillNingyouKisou = 505,      // 236
    AliceSkillNingyouMusou = 520,      // 623
    AliceSkillNingyouKasou = 525,      // 623
    AliceSkillOoedoKarakuriDoll = 530, // 623
    AliceSkillNingyouOkisou = 540,     // 214
    AliceSkillNingyouSensou = 545,     // 214
    AliceSkillNingyouShinki = 560,     // ?
    AliceSkillNingyouSp = 565,         // ?
    AliceSkillSeekerWire = 570         // ?
};

// Indices into skill_levels: command slot + 4 * form, so the levels of
// one command's forms are 4 apart.
enum AliceSkillLevel {
    AliceLevelNingyouSousou = 0,
    AliceLevelNingyouMusou = 1,
    AliceLevelNingyouOkisou = 2,
    AliceLevelNingyouShinki = 3,
    AliceLevelNingyouKisou = 4,
    AliceLevelNingyouKasou = 5,
    AliceLevelNingyouSensou = 6,
    AliceLevelNingyouSp = 7,
    AliceLevelOoedoKarakuriDoll = 9,
    AliceLevelSlot2Form2 = 10, // no card name established
    AliceLevelSeekerWire = 11
};

// Spell card 200 + n is action 600 + n; add SpellAirborne for the air form.
enum AliceSpellAction {
    AliceSpellArtfulSacrifice = 600,
    AliceSpellLittleLegion = 601,
    AliceSpellShanghaiDoll = 602,
    AliceSpellReturnInanimateness = 603,
    AliceSpellDollsWar = 604,
    AliceSpellHouraiDoll = 605,
    AliceSpellSeekerDolls = 606,
    AliceSpellHollandDoll = 607,
    AliceSpellFutureBunraku = 608,
    AliceSpellTripWire = 609
};

// Hand record ids of the spell cards.
enum AliceSpellCard {
    AliceCardArtfulSacrifice = 200,
    AliceCardLittleLegion = 201,
    AliceCardShanghaiDoll = 202,
    AliceCardReturnInanimateness = 203,
    AliceCardDollsWar = 204,
    AliceCardHouraiDoll = 205,
    AliceCardSeekerDolls = 206,
    AliceCardHollandDoll = 207,
    AliceCardFutureBunraku = 208,
    AliceCardTripWire = 209
};

// Story records are the spell id plus a BattleDifficulty.
enum AliceStorySpell {
    AliceStorySuicideSquad = 0,
    AliceStorySoldierOfCross = 4,
    AliceStorySoullessFolkDance = 8
};

// Actions the story controller selects for each story spell.
enum AliceStoryAction {
    AliceSuicideSquadPatternA = 710,
    AliceSuicideSquadPatternB = 711,
    AliceSoldierOfCrossPatternA = 720,
    AliceSoldierOfCrossPatternB = 721,
    AliceSoullessFolkDancePattern = 730
};

// Object actions, named after the move that spawns them.
enum AliceObjectAction {
    AliceObjectShotBChild = 800,
    AliceObjectShotBA = 801,
    AliceObjectShotBB = 802,
    AliceObjectShot6B = 803,
    AliceObjectShot6BChild = 804,
    AliceObjectDeployableDollChild = 806,
    AliceObjectShot6BChildB = 807,
    AliceObjectNingyouSousou = 810,
    AliceObjectNingyouKisou = 811,
    AliceObjectNingyouMusou = 815,
    AliceObjectNingyouKasou = 816,
    AliceObjectOoedoKarakuriDoll = 817,
    AliceObjectNingyouOkisou = 820,
    AliceObjectNingyouSensou = 821,
    AliceObjectSummonOrbitDoll = 830,
    AliceObjectOrbitDollActivation = 831,
    AliceObjectOrbitDollAllActivation = 834,
    AliceObjectMelee = 849,
    AliceObjectArtfulSacrifice = 850,
    AliceObjectLittleLegion = 851,
    AliceObjectShanghaiDoll = 852,
    AliceObjectReturnInanimateness = 853,
    AliceObjectDollsWar = 854,
    AliceObjectHouraiDoll = 855,
    AliceObjectSeekerDolls = 856,
    AliceObjectHollandDoll = 857,
    AliceObjectFutureBunraku = 858,
    AliceStoryObjectSuicideSquad = 900,
    AliceStoryObjectSoldierOfCross = 901,
    AliceStoryObjectSoullessFolkDance = 902,
    AliceStoryObjectSoullessFolkDanceChild = 903
};

} // namespace th105
