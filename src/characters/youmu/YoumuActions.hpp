#pragma once

#include "characters/FighterCommandBits.hpp"

namespace th105 {

// Names follow data/csv/youmu/spellcard.csv and storyspell.csv; docs/ACTION_IDS.md
// lists the Japanese originals.

// Skill action = 500 + 20 * slot + 5 * variant, plus a FighterSkillForm.
// Skill card 100 + 4 * variant + slot selects the variant.
enum YoumuSkillAction {
    YoumuSkillHanshaGekaiZan = 500,  // 236
    YoumuSkillKekkaFuzaZan = 505,    // 236
    YoumuSkillSlot0Form2 = 510,      // no card
    YoumuSkillGengetsuZan = 520,     // 623
    YoumuSkillFushiOriMuken = 525,   // 623
    YoumuSkillKeiganKen = 530,       // 623
    YoumuSkillShoujiRutenZan = 540,  // 214
    YoumuSkillShinshouZan = 545,     // 214
    YoumuSkillSlot2Form2 = 550,      // no card
    YoumuSkillYorimashiNoBaku = 560, // 2N2
    YoumuSkillAshikiTama = 565,      // 2N2
    YoumuSkillKushibiHanshin = 570   // 2N2
};

// Indices into skill_levels: command slot + 4 * form, so the levels of
// one command's forms are 4 apart.
enum YoumuSkillLevel {
    YoumuLevelHanshaGekaiZan = 0,
    YoumuLevelGengetsuZan = 1,
    YoumuLevelShoujiRutenZan = 2,
    YoumuLevelYorimashiNoBaku = 3,
    YoumuLevelKekkaFuzaZan = 4,
    YoumuLevelFushiOriMuken = 5,
    YoumuLevelShinshouZan = 6,
    YoumuLevelAshikiTama = 7,
    YoumuLevelSlot0Form2 = 8, // no card name established
    YoumuLevelKeiganKen = 9,
    YoumuLevelSlot2Form2 = 10, // no card name established
    YoumuLevelKushibiHanshin = 11
};

// Spell card 200 + n is action 600 + n; add SpellAirborne for the air form.
enum YoumuSpellAction {
    YoumuSpellGenseiZan = 600,
    YoumuSpellMeisouZan = 601,
    YoumuSpellYuumeiNoKurin = 602,
    YoumuSpellMiraiEigouZan = 603,
    YoumuSpellMeishinJikouZan = 604,
    YoumuSpellYuumeiGumonji = 605,
    YoumuSpellOukaSenSen = 606,
    YoumuSpellJoubutsuTokudatsuZan = 607
};

// Hand record ids of the spell cards.
enum YoumuSpellCard {
    YoumuCardGenseiZan = 200,
    YoumuCardMeisouZan = 201,
    YoumuCardYuumeiNoKurin = 202,
    YoumuCardMiraiEigouZan = 203,
    YoumuCardMeishinJikouZan = 204,
    YoumuCardYuumeiGumonji = 205,
    YoumuCardOukaSenSen = 206,
    YoumuCardJoubutsuTokudatsuZan = 207
};

// Story records are the spell id plus a BattleDifficulty.
enum YoumuStorySpell {
    YoumuStoryTennyoGaeshi = 0,
    YoumuStorySenSenSanka = 4,
    YoumuStorySoumokuJoubutsuZan = 8,
    YoumuStoryRoukanMindsEye = 12
};

// Actions the story controller selects for each story spell.
enum YoumuStoryAction {
    YoumuTennyoGaeshiPattern = 710,
    YoumuSenSenSankaPattern = 720,
    YoumuSoumokuJoubutsuZanPatternA = 730,
    YoumuSoumokuJoubutsuZanPatternB = 731,
    YoumuRoukanMindsEyePattern = 740
};

// Object actions, named after the move that spawns them.
enum YoumuObjectAction {
    YoumuObjectShotB = 800,
    YoumuObjectPhantomChildA = 801,
    YoumuObjectHanshaGekaiZanA = 810,
    YoumuObjectGengetsuZan = 811,
    YoumuObjectShoujiRutenZan = 812,
    YoumuObjectPhantomChildB = 813,
    YoumuObjectKekkaFuzaZan = 815,
    YoumuObjectShinshouZan = 817,
    YoumuObjectPhantomChildC = 818,
    YoumuObjectUnlistedSkill = 820,
    YoumuObjectKeiganKen = 821,
    YoumuObjectPhantomChildD = 823,
    YoumuObjectMelee = 848,
    YoumuObjectGenseiZan = 850,
    YoumuObjectMeisouZan = 851,
    YoumuObjectYuumeiNoKurin = 852,
    YoumuObjectMiraiEigouZan = 853,
    YoumuObjectMeishinJikouZan = 854,
    YoumuObjectYuumeiGumonji = 855,
    YoumuObjectOukaSenSen = 856,
    YoumuObjectJoubutsuTokudatsuZan = 857,
    YoumuStoryObjectTennyoGaeshi = 900,
    YoumuObjectHanshaGekaiZanB = 901,
    YoumuStoryObjectSoumokuJoubutsuZan = 902
};

// Reached from another move or a special input; no card table names them.
enum YoumuFollowUpAction { YoumuAttackFar2A = 311, YoumuAttackAAAAA = 323 };

// Scenario commands only this fighter's handler implements.
enum YoumuStoryCommand { YoumuStoryCommandSecondRunOff = 104 };

} // namespace th105
