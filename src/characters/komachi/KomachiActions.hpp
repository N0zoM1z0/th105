#pragma once

#include "characters/FighterCommandBits.hpp"

namespace th105 {

// Names follow data/csv/komachi/spellcard.csv and storyspell.csv; docs/ACTION_IDS.md
// lists the Japanese originals.

// Skill action = 500 + 20 * slot + 5 * variant, plus a FighterSkillForm.
// Skill card 100 + 4 * variant + slot selects the variant.
enum KomachiSkillAction {
    KomachiSkillMayowazuIkitaHitodama = 500, // 236
    KomachiSkillReaperScythe = 505,          // 236
    KomachiSkillPassingHitodama = 510,       // 236
    KomachiSkillJibakurei = 520,             // 623
    KomachiSkillShideNoKaze = 525,           // 623
    KomachiSkillSlot1Form2 = 530,            // no card
    KomachiSkillDakkonNoGi = 540,            // 2N2
    KomachiSkillMugenNoMichi = 545,          // 2N2
    KomachiSkillTrialWelcome = 550,          // 2N2
    KomachiSkillLazyFuyuurei = 560,          // 214
    KomachiSkillLonelyJibakurei = 565        // 214
};

// Indices into skill_levels: command slot + 4 * form, so the levels of
// one command's forms are 4 apart.
enum KomachiSkillLevel {
    KomachiLevelMayowazuIkitaHitodama = 0,
    KomachiLevelJibakurei = 1,
    KomachiLevelDakkonNoGi = 2,
    KomachiLevelLazyFuyuurei = 3,
    KomachiLevelReaperScythe = 4,
    KomachiLevelShideNoKaze = 5,
    KomachiLevelMugenNoMichi = 6,
    KomachiLevelLonelyJibakurei = 7,
    KomachiLevelPassingHitodama = 8,
    KomachiLevelSlot1Form2 = 9, // no card name established
    KomachiLevelTrialWelcome = 10
};

// Spell card 200 + n is action 600 + n; add SpellAirborne for the air form.
enum KomachiSpellAction {
    KomachiSpellRiverFlow = 600,
    KomachiSpellShortLife = 601,
    KomachiSpellWanderingFuyuurei = 602,
    KomachiSpellYaegiriFerry = 603,
    KomachiSpellFushakuShinmyou = 604,
    KomachiSpellGrudgeJibakurei = 605,
    KomachiSpellSenbetsuScythe = 606,
    KomachiSpellMugenNoHazama = 611,
    KomachiSpellUnlisted212 = 612, // no card
    KomachiSpellUnlisted213 = 613, // no card
    KomachiSpellUnlisted215 = 615  // no card
};

// Hand record ids of the spell cards.
enum KomachiSpellCard {
    KomachiCardRiverFlow = 200,
    KomachiCardShortLife = 201,
    KomachiCardWanderingFuyuurei = 202,
    KomachiCardYaegiriFerry = 203,
    KomachiCardFushakuShinmyou = 204,
    KomachiCardGrudgeJibakurei = 205,
    KomachiCardSenbetsuScythe = 206,
    KomachiCardMugenNoHazama = 211,
    KomachiCardUnlisted212 = 212 // no card
};

// Story records are the spell id plus a BattleDifficulty.
enum KomachiStorySpell {
    KomachiStoryAwakenedJibakurei = 0,
    KomachiStorySenbetsuScythe = 4,
    KomachiStorySoulGame = 8
};

// Actions the story controller selects for each story spell.
enum KomachiStoryAction {
    KomachiAwakenedJibakureiPatternA = 710,
    KomachiAwakenedJibakureiPatternB = 711,
    KomachiSenbetsuScythePattern = 720,
    KomachiSoulGamePatternA = 730,
    KomachiSoulGamePatternB = 732
};

// Object actions, named after the move that spawns them.
enum KomachiObjectAction {
    KomachiObjectShotB = 800,
    KomachiObjectShotC = 801,
    KomachiObjectUnlistedSkill = 807,
    KomachiObjectLazyFuyuureiA = 808,
    KomachiObjectMayowazuIkitaHitodama = 810,
    KomachiObjectReaperScythe = 811,
    KomachiObjectPassingHitodama = 812,
    KomachiObjectJibakurei = 815,
    KomachiObjectDakkonNoGiA = 817,
    KomachiObjectDakkonNoGiB = 820,
    KomachiObjectMugenNoMichi = 821,
    KomachiObjectTrialWelcome = 822,
    KomachiObjectLonelyJibakureiA = 824,
    KomachiObjectLazyFuyuureiB = 825,
    KomachiObjectLonelyJibakureiB = 827,
    KomachiObjectRiverFlow = 850,
    KomachiObjectWanderingFuyuurei = 852,
    KomachiObjectYaegiriFerry = 853,
    KomachiObjectFushakuShinmyou = 854,
    KomachiObjectGrudgeJibakurei = 855,
    KomachiObjectSenbetsuScythe = 856,
    KomachiObjectMugenNoHazama = 861,
    KomachiStoryObjectAwakenedJibakurei = 900,
    KomachiStoryObjectSenbetsuScythe = 901,
    KomachiStoryObjectSoulGameA = 902,
    KomachiStoryObjectSoulGameB = 930,
    KomachiObjectRiverFlowCastEffect = 990,
};

} // namespace th105
