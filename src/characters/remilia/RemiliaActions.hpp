#pragma once

#include "characters/FighterCommandBits.hpp"

namespace th105 {

// Names follow data/csv/remilia/spellcard.csv and storyspell.csv; docs/ACTION_IDS.md
// lists the Japanese originals.

// Skill action = 500 + 20 * slot + 5 * variant, plus a FighterSkillForm.
// Skill card 100 + 4 * variant + slot selects the variant.
enum RemiliaSkillAction {
    RemiliaSkillDemonLordWalk = 500,    // 236
    RemiliaSkillVampireClaw = 505,      // 236
    RemiliaSkillSlot0Form2 = 510,       // no card
    RemiliaSkillServantFlier = 520,     // 214
    RemiliaSkillChainGang = 525,        // 214
    RemiliaSkillDemonsDinnerFork = 530, // 214
    RemiliaSkillDemonLordCradle = 540,  // 623
    RemiliaSkillRocketKickUp = 545,     // 623
    RemiliaSkillDemonLordArrow = 560,   // 2N2
    RemiliaSkillSealingFear = 565       // 2N2
};

// Indices into skill_levels: command slot + 4 * form, so the levels of
// one command's forms are 4 apart.
enum RemiliaSkillLevel {
    RemiliaLevelDemonLordWalk = 0,
    RemiliaLevelServantFlier = 1,
    RemiliaLevelDemonLordCradle = 2,
    RemiliaLevelDemonLordArrow = 3,
    RemiliaLevelVampireClaw = 4,
    RemiliaLevelChainGang = 5,
    RemiliaLevelRocketKickUp = 6,
    RemiliaLevelSealingFear = 7,
    RemiliaLevelSlot0Form2 = 8, // no card name established
    RemiliaLevelDemonsDinnerFork = 9,
    RemiliaLevelSlot3Form2 = 11 // no card name established
};

// Spell card 200 + n is action 600 + n; add SpellAirborne for the air form.
enum RemiliaSpellAction {
    RemiliaSpellRedNightlessCastle = 600,
    RemiliaSpellHeartBreak = 601,
    RemiliaSpellDemonKingCradle = 602,
    RemiliaSpellScarletDevil = 603,
    RemiliaSpellSpearTheGungnir = 604,
    RemiliaSpellDraculaCradle = 605,
    RemiliaSpellBadLadyScramble = 606,
    RemiliaSpellMiserableFate = 607,
    RemiliaSpellUnlisted208 = 608, // no card
    RemiliaSpellUnlisted210 = 610, // no card
    RemiliaSpellUnlisted211 = 611, // no card
    RemiliaSpellUnlisted212 = 612, // no card
    RemiliaSpellUnlisted213 = 613, // no card
    RemiliaSpellUnlisted215 = 615  // no card
};

// Hand record ids of the spell cards.
enum RemiliaSpellCard {
    RemiliaCardRedNightlessCastle = 200,
    RemiliaCardHeartBreak = 201,
    RemiliaCardDemonKingCradle = 202,
    RemiliaCardScarletDevil = 203,
    RemiliaCardSpearTheGungnir = 204,
    RemiliaCardDraculaCradle = 205,
    RemiliaCardBadLadyScramble = 206,
    RemiliaCardMiserableFate = 207
};

// Story records are the spell id plus a BattleDifficulty.
enum RemiliaStorySpell {
    RemiliaStoryMiserableFate = 0,
    RemiliaStoryBombardNight = 4,
    RemiliaStoryVampireSwoop = 8,
    RemiliaStoryRemiliaStalker = 12
};

// Actions the story controller selects for each story spell.
enum RemiliaStoryAction {
    RemiliaMiserableFatePattern = 710,
    RemiliaBombardNightPatternA = 720,
    RemiliaBombardNightPatternB = 721,
    RemiliaVampireSwoopPatternA = 730,
    RemiliaVampireSwoopPatternB = 731,
    RemiliaRemiliaStalkerPattern = 740
};

// Object actions, named after the move that spawns them.
enum RemiliaObjectAction {
    RemiliaObjectShotB = 800,
    RemiliaObjectShotC = 801,
    RemiliaObjectUnlistedSkill = 807,
    RemiliaObjectDemonLordWalkA = 810,
    RemiliaObjectVampireClaw = 811,
    RemiliaObjectServantFlier = 815,
    RemiliaObjectChainGang = 816,
    RemiliaObjectDemonsDinnerFork = 817,
    RemiliaObjectDashShotC = 819,
    RemiliaObjectDemonLordCradle = 820,
    RemiliaObjectDemonLordWalkB = 821,
    RemiliaObjectDemonLordArrow = 825,
    RemiliaObjectSealingFear = 826,
    RemiliaObjectMelee = 848,
    RemiliaObjectRedNightlessCastle = 850,
    RemiliaObjectHeartBreak = 851,
    RemiliaObjectDemonKingCradle = 852,
    RemiliaObjectScarletDevil = 853,
    RemiliaObjectSpearTheGungnir = 854,
    RemiliaObjectDraculaCradle = 855,
    RemiliaObjectBadLadyScramble = 856,
    RemiliaObjectMiserableFate = 857,
    RemiliaStoryObjectMiserableFate = 900,
    RemiliaStoryObjectBombardNight = 901,
    RemiliaStoryObjectVampireSwoop = 902,
    RemiliaStoryObjectRemiliaStalker = 903,
    RemiliaObjectRedNightlessCastleCastEffect = 990,
};

// Reached from another move or a special input; no card table names them.
enum RemiliaFollowUpAction { RemiliaAirAttackAA = 325 };

// Later stages, unselected alternates and event actions of the story patterns.
enum RemiliaStoryStageAction {
    RemiliaMiserableFatePatternB = 711,
    RemiliaRemiliaStalkerFollowUp = 741
};

} // namespace th105
