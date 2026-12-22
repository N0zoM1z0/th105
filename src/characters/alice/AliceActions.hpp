#pragma once

#include "characters/FighterCommandBits.hpp"

namespace th105 {

// Names follow data/csv/alice/spellcard.csv and storyspell.csv; docs/ACTION_IDS.md
// lists the Japanese originals.

// Skill action = 500 + 20 * slot + 5 * variant, plus a FighterSkillForm.
// Skill card 100 + 4 * variant + slot selects the variant.
enum AliceSkillAction {
    AliceSkillNingyouSousou = 500, // 236
    AliceSkillNingyouKisou = 505, // 236
    AliceSkillNingyouMusou = 520, // 623
    AliceSkillNingyouKasou = 525, // 623
    AliceSkillOoedoKarakuriDoll = 530, // 623
    AliceSkillNingyouOkisou = 540, // 214
    AliceSkillNingyouSensou = 545, // 214
    AliceSkillNingyouShinki = 560, // ?
    AliceSkillNingyouSp = 565, // ?
    AliceSkillSeekerWire = 570 // ?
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

} // namespace th105
