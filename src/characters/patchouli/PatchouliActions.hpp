#pragma once

#include "characters/FighterCommandBits.hpp"

namespace th105 {

// Names follow data/csv/patchouli/spellcard.csv and storyspell.csv; docs/ACTION_IDS.md
// lists the Japanese originals.

// Skill action = 500 + 20 * slot + 5 * variant, plus a FighterSkillForm.
// Skill card 100 + 5 * variant + slot selects the variant.
enum PatchouliSkillAction {
    PatchouliSkillSummerRed = 500,       // 236
    PatchouliSkillSummerFlame = 505,     // 236
    PatchouliSkillWinterElement = 520,   // 2N2
    PatchouliSkillCondensedBubble = 525, // 2N2
    PatchouliSkillSpringWind = 540,      // 623
    PatchouliSkillFlashOfSpring = 545,   // 623
    PatchouliSkillAutumnEdge = 560,      // 214
    PatchouliSkillAutumnBlade = 565,     // 214
    PatchouliSkillSlot3Form2 = 570,      // no card
    PatchouliSkillDoyouSpear = 580,      // 421
    PatchouliSkillEmeraldCity = 585      // 421
};

// Indices into skill_levels: command slot + 5 * form, so the levels of
// one command's forms are 5 apart.
enum PatchouliSkillLevel {
    PatchouliLevelSummerRed = 0,
    PatchouliLevelWinterElement = 1,
    PatchouliLevelSpringWind = 2,
    PatchouliLevelAutumnEdge = 3,
    PatchouliLevelDoyouSpear = 4,
    PatchouliLevelSummerFlame = 5,
    PatchouliLevelCondensedBubble = 6,
    PatchouliLevelFlashOfSpring = 7,
    PatchouliLevelAutumnBlade = 8,
    PatchouliLevelEmeraldCity = 9,
    PatchouliLevelSlot0Form2 = 10, // no card name established
    PatchouliLevelSlot3Form2 = 13  // no card name established
};

// Spell card 200 + n is action 600 + n; add SpellAirborne for the air form.
enum PatchouliSpellAction {
    PatchouliSpellStElmoPillar = 600,
    PatchouliSpellNoachianDeluge = 601,
    PatchouliSpellElementalHarvester = 602,
    PatchouliSpellRoyalFlare = 603,
    PatchouliSpellSilentSelene = 604,
    PatchouliSpellPhilosophersStone = 605,
    PatchouliSpellJellyfishPrincess = 606,
    PatchouliSpellSatelliteHimawari = 607,
    PatchouliSpellPhotosynthesis = 610,
    PatchouliSpellUnlisted212 = 612, // no card
    PatchouliSpellUnlisted213 = 613, // no card
    PatchouliSpellUnlisted215 = 615  // no card
};

// Hand record ids of the spell cards.
enum PatchouliSpellCard {
    PatchouliCardStElmoPillar = 200,
    PatchouliCardNoachianDeluge = 201,
    PatchouliCardElementalHarvester = 202,
    PatchouliCardRoyalFlare = 203,
    PatchouliCardSilentSelene = 204,
    PatchouliCardPhilosophersStone = 205,
    PatchouliCardJellyfishPrincess = 206,
    PatchouliCardSatelliteHimawari = 207,
    PatchouliCardPhotosynthesis = 210
};

// Story records are the spell id plus a BattleDifficulty.
enum PatchouliStorySpell {
    PatchouliStoryAkibaSummer = 0,
    PatchouliStoryJellyfishPrincess = 4,
    PatchouliStorySunshineReflector = 8
};

// Actions the story controller selects for each story spell.
enum PatchouliStoryAction {
    PatchouliAkibaSummerPattern = 710,
    PatchouliJellyfishPrincessPatternA = 720,
    PatchouliJellyfishPrincessPatternB = 721,
    PatchouliSunshineReflectorPattern = 730
};

// Object actions, named after the move that spawns them.
enum PatchouliObjectAction {
    PatchouliObjectShot4B = 800,
    PatchouliObjectShotC = 801,
    PatchouliObjectUnlistedSkill = 807,
    PatchouliObjectSummerRed = 810,
    PatchouliObjectSummerFlame = 811,
    PatchouliObjectWinterElement = 815,
    PatchouliObjectCondensedBubble = 816,
    PatchouliObjectAttackAAAA = 819,
    PatchouliObjectSpringWind = 820,
    PatchouliObjectFlashOfSpring = 821,
    PatchouliObjectAutumnEdge = 825,
    PatchouliObjectAutumnBlade = 826,
    PatchouliObjectUnlistedSkillSlot4 = 827,
    PatchouliObjectDoyouSpear = 830,
    PatchouliObjectEmeraldCity = 831,
    PatchouliObjectMelee = 848,
    PatchouliObjectStElmoPillarA = 850,
    PatchouliObjectNoachianDeluge = 851,
    PatchouliObjectElementalHarvester = 852,
    PatchouliObjectRoyalFlare = 853,
    PatchouliObjectSilentSelene = 854,
    PatchouliObjectJellyfishPrincess = 856,
    PatchouliObjectSatelliteHimawari = 857,
    PatchouliObjectPhotosynthesis = 860,
    PatchouliObjectStElmoPillarB = 890,
    PatchouliStoryObjectAkibaSummer = 900,
    PatchouliObjectJellyfishPrincessChild = 910,
    PatchouliStoryObjectSunshineReflector = 920
};

// Scenario commands only this fighter's handler implements.
enum PatchouliStoryCommand { PatchouliStoryCommandDrizzle = 104 };

} // namespace th105
