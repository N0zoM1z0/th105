#pragma once

#include "characters/FighterCommandBits.hpp"

namespace th105 {

// Names follow data/csv/udonge/spellcard.csv and storyspell.csv; docs/ACTION_IDS.md
// lists the Japanese originals.

// Skill action = 500 + 20 * slot + 5 * variant, plus a FighterSkillForm.
// Skill card 100 + 4 * variant + slot selects the variant.
enum UdongeSkillAction {
    UdongeSkillMindExplosion = 500, // 236
    UdongeSkillMindBending = 505, // 236
    UdongeSkillMindDropping = 510, // 236
    UdongeSkillIllusionaryBlast = 520, // 214
    UdongeSkillEyesightCleaning = 525, // 214
    UdongeSkillRippleVision = 530, // 214
    UdongeSkillFieldUltraRed = 540, // 623
    UdongeSkillFieldUltraViolet = 545, // 623
    UdongeSkillUnderSenseBreak = 550, // 623
    UdongeSkillDisbeliefAspect = 560, // 2N2
    UdongeSkillDisorderEye = 565 // 2N2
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

} // namespace th105
