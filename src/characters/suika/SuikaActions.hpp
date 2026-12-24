#pragma once

#include "characters/FighterCommandBits.hpp"

namespace th105 {

// Names follow data/csv/suika/spellcard.csv and storyspell.csv; docs/ACTION_IDS.md
// lists the Japanese originals.

// Skill action = 500 + 20 * slot + 5 * variant, plus a FighterSkillForm.
// Skill card 100 + 4 * variant + slot selects the variant.
enum SuikaSkillAction {
    SuikaSkillYoukiMitsu = 500, // 236
    SuikaSkillGanKiDama = 505,  // 236
    SuikaSkillJireiMitsu = 520, // 623
    SuikaSkillJireiSo = 525,    // 623
    SuikaSkillHiOni = 530,      // 623
    SuikaSkillYoukiSo = 540,    // 214
    SuikaSkillEnmu = 545,       // 214
    SuikaSkillSuiki = 560,      // 2N2
    SuikaSkillSoki = 565        // 2N2
};

// Indices into skill_levels: command slot + 4 * form, so the levels of
// one command's forms are 4 apart.
enum SuikaSkillLevel {
    SuikaLevelYoukiMitsu = 0,
    SuikaLevelJireiMitsu = 1,
    SuikaLevelYoukiSo = 2,
    SuikaLevelSuiki = 3,
    SuikaLevelGanKiDama = 4,
    SuikaLevelJireiSo = 5,
    SuikaLevelEnmu = 6,
    SuikaLevelSoki = 7,
    SuikaLevelHiOni = 9
};

// Spell card 200 + n is action 600 + n; add SpellAirborne for the air form.
enum SuikaSpellAction {
    SuikaSpellTogakushiyamaNage = 600,
    SuikaSpellKibakuNoJutsu = 601,
    SuikaSpellMissingPower = 602,
    SuikaSpellTajikaraNage = 603,
    SuikaSpellSegakiShibari = 604,
    SuikaSpellMissingPurplePower = 605,
    SuikaSpellUnshuuMusan = 606,
    SuikaSpellRinkaJutsu = 607,
    SuikaSpellOoeyamaMinagoroshi = 608,
    SuikaSpellUnlisted210 = 610, // no card
    SuikaSpellUnlisted211 = 611, // no card
    SuikaSpellUnlisted212 = 612, // no card
    SuikaSpellUnlisted213 = 613, // no card
    SuikaSpellUnlisted215 = 615  // no card
};

// Hand record ids of the spell cards.
enum SuikaSpellCard {
    SuikaCardTogakushiyamaNage = 200,
    SuikaCardKibakuNoJutsu = 201,
    SuikaCardMissingPower = 202,
    SuikaCardTajikaraNage = 203,
    SuikaCardSegakiShibari = 204,
    SuikaCardMissingPurplePower = 205,
    SuikaCardUnshuuMusan = 206,
    SuikaCardRinkaJutsu = 207,
    SuikaCardOoeyamaMinagoroshi = 208
};

// Story records are the spell id plus a BattleDifficulty.
enum SuikaStorySpell {
    SuikaStoryOniDeepBreath = 0,
    SuikaStoryActiveJirei = 4,
    SuikaStoryMissingPurplePower = 8,
    SuikaStoryMouMouMeiMu = 12,
    SuikaStoryMillionOni = 16
};

// Actions the story controller selects for each story spell.
enum SuikaStoryAction {
    SuikaOniDeepBreathPatternA = 710,
    SuikaOniDeepBreathPatternB = 711,
    SuikaActiveJireiPattern = 720,
    SuikaMissingPurplePowerPattern = 730,
    SuikaMouMouMeiMuPattern = 740,
    SuikaMillionOniPattern = 750
};

// Object actions, named after the move that spawns them.
enum SuikaObjectAction {
    SuikaObjectShotB = 800,
    SuikaObjectShotC = 801,
    SuikaObjectUnlistedSkill = 807,
    SuikaObjectSuikiA = 808,
    SuikaObjectYoukiMitsu = 810,
    SuikaObjectJireiMitsu = 811,
    SuikaObjectYoukiSo = 812,
    SuikaObjectSuikiB = 813,
    SuikaObjectGanKiDama = 815,
    SuikaObjectJireiSo = 816,
    SuikaObjectEnmu = 817,
    SuikaObjectSoki = 818,
    SuikaObjectHiOni = 821,
    SuikaObjectMelee = 848,
    SuikaObjectTogakushiyamaNage = 850,
    SuikaObjectKibakuNoJutsu = 851,
    SuikaObjectMissingPower = 852,
    SuikaObjectTajikaraNage = 853,
    SuikaObjectSpiritDrainGrab = 854,
    SuikaStoryObjectMissingPurplePowerA = 855,
    SuikaObjectUnshuuMusan = 856,
    SuikaObjectRinkaJutsu = 857,
    SuikaObjectOoeyamaMinagoroshi = 858,
    SuikaStoryObjectOniDeepBreathA = 900,
    SuikaStoryObjectOniDeepBreathB = 901,
    SuikaStoryObjectActiveJirei = 910,
    SuikaStoryObjectMissingPurplePowerB = 920,
    SuikaStoryObjectMissingPurplePowerC = 921,
    SuikaStoryObjectMouMouMeiMu = 930,
    SuikaStoryObjectMillionOni = 940
};

// Reached from another move or a special input; no card table names them.
enum SuikaFollowUpAction { SuikaDashSlide = 205 };

// Attacks with animations that no input or story code selects.
enum SuikaUnselectedAction { SuikaLeapAttack = 330, SuikaRollAttack = 331 };

// Later stages, unselected alternates and event actions of the story patterns.
enum SuikaStoryStageAction { SuikaMillionOniFollowUp = 751 };

// Scenario commands only this fighter's handler implements.
enum SuikaStoryCommand { SuikaStoryCommandReleasePose = 107 };

} // namespace th105
