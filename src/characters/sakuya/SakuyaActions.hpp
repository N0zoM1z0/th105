#pragma once

#include "characters/FighterCommandBits.hpp"

namespace th105 {

// Names follow data/csv/sakuya/spellcard.csv and storyspell.csv; docs/ACTION_IDS.md
// lists the Japanese originals.

// Skill action = 500 + 20 * slot + 5 * variant, plus a FighterSkillForm.
// Skill card 100 + 4 * variant + slot selects the variant.
enum SakuyaSkillAction {
    SakuyaSkillCloseUpMagic = 500, // 623
    SakuyaSkillPropellingSilver = 505, // 623
    SakuyaSkillBounceNoBounce = 520, // 214
    SakuyaSkillSquareRicochet = 525, // 214
    SakuyaSkillMagicStarSword = 540, // 236
    SakuyaSkillRikenNoKen = 545, // 236
    SakuyaSkillVanishingEverything = 560, // 2N2
    SakuyaSkillPerfectMaid = 565 // 2N2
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
    SakuyaSpellStopwatch = 609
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

} // namespace th105
