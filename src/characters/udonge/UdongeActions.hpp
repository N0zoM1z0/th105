#pragma once

#include "characters/FighterCommandBits.hpp"

namespace th105 {

// Names follow data/csv/udonge/spellcard.csv and storyspell.csv; docs/ACTION_IDS.md
// lists the Japanese originals.

// Skill action = 500 + 20 * slot + 5 * variant, plus a FighterSkillForm.
// Skill card 100 + 4 * variant + slot selects the variant.
enum UdongeSkillAction {
    UdongeSkillMindExplosion = 500,    // 236
    UdongeSkillMindBending = 505,      // 236
    UdongeSkillMindDropping = 510,     // 236
    UdongeSkillIllusionaryBlast = 520, // 214
    UdongeSkillEyesightCleaning = 525, // 214
    UdongeSkillRippleVision = 530,     // 214
    UdongeSkillFieldUltraRed = 540,    // 623
    UdongeSkillFieldUltraViolet = 545, // 623
    UdongeSkillUnderSenseBreak = 550,  // 623
    UdongeSkillDisbeliefAspect = 560,  // 2N2
    UdongeSkillDisorderEye = 565,      // 2N2
    UdongeSkillSlot3Form2 = 570        // no card
};

// Indices into skill_levels: command slot + 4 * form, so the levels of
// one command's forms are 4 apart.
enum UdongeSkillLevel {
    UdongeLevelMindExplosion = 0,
    UdongeLevelIllusionaryBlast = 1,
    UdongeLevelFieldUltraRed = 2,
    UdongeLevelDisbeliefAspect = 3,
    UdongeLevelMindBending = 4,
    UdongeLevelEyesightCleaning = 5,
    UdongeLevelFieldUltraViolet = 6,
    UdongeLevelDisorderEye = 7,
    UdongeLevelMindDropping = 8,
    UdongeLevelRippleVision = 9,
    UdongeLevelUnderSenseBreak = 10,
    UdongeLevelSlot3Form2 = 11 // no card name established
};

// Spell card 200 + n is action 600 + n; add SpellAirborne for the air form.
enum UdongeSpellAction {
    UdongeSpellCorollaVision = 600,
    UdongeSpellMindStarmine = 602,
    UdongeSpellCrownVision = 603,
    UdongeSpellLunaticRedEyes = 605,
    UdongeSpellDemotivation = 606,
    UdongeSpellDiscarder = 607,
    UdongeSpellGasWeaveBall = 608,
    UdongeSpellKokushiMusouPill = 609
};

// Hand record ids of the spell cards.
enum UdongeSpellCard {
    UdongeCardCorollaVision = 200,
    UdongeCardMindStarmine = 202,
    UdongeCardCrownVision = 203,
    UdongeCardLunaticRedEyes = 205,
    UdongeCardDemotivation = 206,
    UdongeCardDiscarder = 207,
    UdongeCardGasWeaveBall = 208,
    UdongeCardKokushiMusouPill = 209
};

// Story records are the spell id plus a BattleDifficulty.
enum UdongeStorySpell {
    UdongeStoryObsessioner = 0,
    UdongeStoryBluffBarrage = 4,
    UdongeStoryParallelCross = 8
};

// Actions the story controller selects for each story spell.
enum UdongeStoryAction {
    UdongeObsessionerPattern = 710,
    UdongeBluffBarragePatternA = 725,
    UdongeBluffBarragePatternB = 726,
    UdongeParallelCrossPattern = 730
};

// Object actions, named after the move that spawns them.
enum UdongeObjectAction {
    UdongeObjectShotB = 800,
    UdongeObjectShotC = 801,
    UdongeObjectShot2C = 802,
    UdongeObjectMindExplosion = 810,
    UdongeObjectMindBending = 811,
    UdongeObjectMindDropping = 812,
    UdongeObjectIllusionaryBlast = 815,
    UdongeObjectEyesightCleaning = 816,
    UdongeObjectRippleVision = 817,
    UdongeObjectFieldUltraRed = 820,
    UdongeObjectFieldUltraViolet = 821,
    UdongeObjectUnderSenseBreak = 822,
    UdongeObjectDisbeliefAspect = 825,
    UdongeObjectDisorderEye = 826,
    UdongeObjectMeleeA = 848,
    UdongeObjectMeleeB = 849,
    UdongeObjectCorollaVision = 850,
    UdongeObjectMindStarmine = 852,
    UdongeObjectCrownVision = 853,
    UdongeObjectLunaticRedEyes = 855,
    UdongeObjectDemotivation = 856,
    UdongeObjectDiscarder = 857,
    UdongeObjectGasWeaveBall = 858,
    UdongeObjectKokushiMusouPill = 859,
    UdongeStoryObjectObsessioner = 900,
    UdongeStoryObjectBluffBarrage = 910,
    UdongeStoryObjectBluffBarrageA = 911,
    UdongeStoryObjectBluffBarrageB = 912,
    UdongeStoryObjectParallelCross = 920
};

// Reached from another move or a special input; no card table names them.
enum UdongeFollowUpAction { UdongeAirAttackLanding = 11 };

// Scenario commands only this fighter's handler implements.
enum UdongeStoryCommand { UdongeStoryCommandSunny = 104 };

} // namespace th105
