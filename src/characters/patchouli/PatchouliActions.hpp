#pragma once

#include "characters/FighterCommandBits.hpp"

namespace th105 {

// Names follow data/csv/patchouli/spellcard.csv and storyspell.csv; docs/ACTION_IDS.md
// lists the Japanese originals.

// Skill action = 500 + 20 * slot + 5 * variant, plus a FighterSkillForm.
// Skill card 100 + 5 * variant + slot selects the variant.
enum PatchouliSkillAction {
    PatchouliSkillSummerRed = 500, // 236
    PatchouliSkillSummerFlame = 505, // 236
    PatchouliSkillWinterElement = 520, // 2N2
    PatchouliSkillCondensedBubble = 525, // 2N2
    PatchouliSkillSpringWind = 540, // 623
    PatchouliSkillFlashOfSpring = 545, // 623
    PatchouliSkillAutumnEdge = 560, // 214
    PatchouliSkillAutumnBlade = 565, // 214
    PatchouliSkillDoyouSpear = 580, // 421
    PatchouliSkillEmeraldCity = 585 // 421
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
    PatchouliSpellPhotosynthesis = 610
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

} // namespace th105
