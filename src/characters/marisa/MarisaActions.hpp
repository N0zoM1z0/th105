#pragma once

#include "characters/FighterCommandBits.hpp"

namespace th105 {

// Names follow data/csv/marisa/spellcard.csv and storyspell.csv; docs/ACTION_IDS.md
// lists the Japanese originals.

// Skill action = 500 + 20 * slot + 5 * variant, plus a FighterSkillForm.
// Skill card 100 + 4 * variant + slot selects the variant.
enum MarisaSkillAction {
    MarisaSkillWitchLeyLine = 500,   // 214
    MarisaSkillRadialStrike = 505,   // 214
    MarisaSkillUpSweep = 510,        // 214
    MarisaSkillMiasmaSweep = 520,    // 623
    MarisaSkillBaskySweeper = 525,   // 623
    MarisaSkillStellarMissile = 530, // 623
    MarisaSkillGroundStardust = 540, // 2N2
    MarisaSkillDevildomTorch = 545,  // 2N2
    MarisaSkillSlot2Form2 = 550,     // no card
    MarisaSkillMeteonicDebris = 560, // 236
    MarisaSkillNarrowSpark = 565,    // 236
    MarisaSkillGreenSpread = 570     // 236
};

// Indices into skill_levels: command slot + 4 * form, so the levels of
// one command's forms are 4 apart.
enum MarisaSkillLevel {
    MarisaLevelWitchLeyLine = 0,
    MarisaLevelMiasmaSweep = 1,
    MarisaLevelGroundStardust = 2,
    MarisaLevelMeteonicDebris = 3,
    MarisaLevelRadialStrike = 4,
    MarisaLevelBaskySweeper = 5,
    MarisaLevelDevildomTorch = 6,
    MarisaLevelNarrowSpark = 7,
    MarisaLevelUpSweep = 8,
    MarisaLevelStellarMissile = 9,
    MarisaLevelSlot2Form2 = 10, // no card name established
    MarisaLevelGreenSpread = 11
};

// Spell card 200 + n is action 600 + n; add SpellAirborne for the air form.
enum MarisaSpellAction {
    MarisaSpellMasterSpark = 600,
    MarisaSpellUnlisted201 = 601, // no card
    MarisaSpellFinalSpark = 602,
    MarisaSpellDragonMeteor = 603,
    MarisaSpellUnlisted204 = 604, // no card
    MarisaSpellStardustReverie = 605,
    MarisaSpellEscapeVelocity = 606,
    MarisaSpellBlazingStar = 607,
    MarisaSpellMeteonicShower = 608,
    MarisaSpellUnlisted209 = 609, // no card
    MarisaSpellUnlisted210 = 610, // no card
    MarisaSpellLuminousStrike = 611,
    MarisaSpellUnlisted212 = 612, // no card
    MarisaSpellUnlisted213 = 613, // no card
    MarisaSpellUnlisted214 = 614, // no card
    MarisaSpellOrrerysSun = 615,
    MarisaSpellUnlisted216 = 616, // no card
    MarisaSpellUnlisted217 = 617, // no card
    MarisaSpellUnlisted218 = 618, // no card
    MarisaSpellFruitfulMasterSpark = 619
};

// Hand record ids of the spell cards.
enum MarisaSpellCard {
    MarisaCardMasterSpark = 200,
    MarisaCardUnlisted201 = 201, // no card
    MarisaCardFinalSpark = 202,
    MarisaCardDragonMeteor = 203,
    MarisaCardUnlisted204 = 204, // no card
    MarisaCardStardustReverie = 205,
    MarisaCardEscapeVelocity = 206,
    MarisaCardBlazingStar = 207,
    MarisaCardMeteonicShower = 208,
    MarisaCardUnlisted209 = 209, // no card
    MarisaCardUnlisted210 = 210, // no card
    MarisaCardLuminousStrike = 211,
    MarisaCardUnlisted212 = 212, // no card
    MarisaCardUnlisted213 = 213, // no card
    MarisaCardUnlisted214 = 214, // no card
    MarisaCardOrrerysSun = 215,
    MarisaCardUnlisted216 = 216, // no card
    MarisaCardUnlisted217 = 217, // no card
    MarisaCardUnlisted218 = 218, // no card
    MarisaCardFruitfulMasterSpark = 219
};

// Story records are the spell id plus a BattleDifficulty.
enum MarisaStorySpell {
    MarisaStoryPolarisUnique = 0,
    MarisaStoryOrrerysUniverse = 4,
    MarisaStoryFruitfulMasterSpark = 8
};

// Actions the story controller selects for each story spell.
enum MarisaStoryAction {
    MarisaPolarisUniquePatternA = 710,
    MarisaPolarisUniquePatternB = 711,
    MarisaOrrerysUniversePattern = 720,
    MarisaLastBeforeFruitfulMasterSpark = 729,
    MarisaFruitfulMasterSparkPatternA = 730,
    MarisaFruitfulMasterSparkPatternB = 732
};

// Object actions, named after the move that spawns them.
enum MarisaObjectAction {
    MarisaObjectShotB = 800,
    MarisaObjectShotC = 801,
    MarisaObjectShot2C = 802,
    MarisaObjectShot6C = 803,
    MarisaObjectMeleeA = 804,
    MarisaObjectUnlistedSkill = 807,
    MarisaObjectWitchLeyLineA = 810,
    MarisaObjectRadialStrike = 811,
    MarisaObjectUpSweep = 812,
    MarisaObjectDevildomTorchA = 816,
    MarisaObjectStellarMissile = 817,
    MarisaObjectGroundStardust = 820,
    MarisaObjectDevildomTorchB = 821,
    MarisaObjectUnlistedSkillSlot3 = 822,
    MarisaObjectMeteonicDebris = 825,
    MarisaObjectNarrowSpark = 826,
    MarisaObjectGreenSpread = 827,
    MarisaObjectMeleeB = 848,
    MarisaObjectWitchLeyLineB = 849,
    MarisaObjectMasterSpark = 850,
    MarisaObjectUnlistedSpell201 = 851,
    MarisaObjectFinalSpark = 852,
    MarisaObjectDragonMeteor = 853,
    MarisaObjectDragonMeteorCastEffect = 854,
    MarisaObjectMasterSparkCastEffect = 855,
    MarisaObjectStardustReverie = 857,
    MarisaObjectBlazingStar = 858,
    MarisaObjectMeteonicShower = 859,
    MarisaObjectLuminousStrike = 860,
    MarisaObjectUnlistedSpell210 = 861,
    MarisaObjectUnlistedSpell212 = 863,
    MarisaObjectFruitfulMasterSpark = 869,
    MarisaStoryObjectPolarisUnique = 900,
    MarisaStoryObjectOrrerysUniverse = 901,
    MarisaStoryObjectFruitfulMasterSpark = 920,
    MarisaStoryObjectFruitfulMasterSparkChild = 921,
    MarisaObjectSparkCharge = 990
};

// Reached from another move or a special input; no card table names them.
enum MarisaFollowUpAction {
    MarisaOrbiterShotB = 420,
    MarisaOrbiterShot2B = 421,
    MarisaOrbiterAirShotB = 422,
    MarisaOrbiterShotC = 430,
    MarisaOrbiterShot2C = 431,
    MarisaOrbiterAirShotC = 432
};

// Later stages, unselected alternates and event actions of the story patterns.
enum MarisaStoryStageAction {
    MarisaOrrerysUniversePatternB = 721,
    MarisaOrrerysUniversePatternC = 722,
    MarisaFruitfulMasterSparkFollowUpA = 731,
    MarisaFruitfulMasterSparkFollowUpB = 733,
    MarisaFruitfulMasterSparkEnd = 734
};

// Scenario commands only this fighter's handler implements.
enum MarisaStoryCommand { MarisaStoryCommandReleasePose = 107 };

} // namespace th105
