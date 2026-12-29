#pragma once

#include "characters/FighterCommandBits.hpp"

namespace th105 {

// Names follow data/csv/tenshi/spellcard.csv and storyspell.csv; docs/ACTION_IDS.md
// lists the Japanese originals.

// Skill action = 500 + 20 * slot + 5 * variant, plus a FighterSkillForm.
// Skill card 100 + 4 * variant + slot selects the variant.
enum TenshiSkillAction {
    TenshiSkillKongiNoKen = 500,         // 214
    TenshiSkillSixQuakes = 505,          // 214
    TenshiSkillPunishmentPillar = 520,   // 2N2
    TenshiSkillGuardianKeystone = 525,   // 2N2
    TenshiSkillHisouNoIkou = 540,        // 236
    TenshiSkillHeavenEarthPress = 545,   // 236
    TenshiSkillHisouNoKen = 560,         // 623
    TenshiSkillScarletThoughtSword = 565 // 623
};

// Indices into skill_levels: command slot + 4 * form, so the levels of
// one command's forms are 4 apart.
enum TenshiSkillLevel {
    TenshiLevelKongiNoKen = 0,
    TenshiLevelPunishmentPillar = 1,
    TenshiLevelHisouNoIkou = 2,
    TenshiLevelHisouNoKen = 3,
    TenshiLevelSixQuakes = 4,
    TenshiLevelGuardianKeystone = 5,
    TenshiLevelHeavenEarthPress = 6,
    TenshiLevelScarletThoughtSword = 7
};

// Spell card 200 + n is action 600 + n; add SpellAirborne for the air form.
enum TenshiSpellAction {
    TenshiSpellFujouDojouNoKen = 600,
    TenshiSpellHisouHiHisouNoKen = 601,
    TenshiSpellTendouZehiNoKen = 602,
    TenshiSpellSenyuuKourakuNoKen = 603,
    TenshiSpellTenkeiKishouNoKen = 604,
    TenshiSpellKanameishiPress = 605,
    TenshiSpellMunenMusou = 606,
    TenshiSpellScarletWeatherRhapsody = 607
};

// Hand record ids of the spell cards.
enum TenshiSpellCard {
    TenshiCardFujouDojouNoKen = 200,
    TenshiCardHisouHiHisouNoKen = 201,
    TenshiCardTendouZehiNoKen = 202,
    TenshiCardSenyuuKourakuNoKen = 203,
    TenshiCardTenkeiKishouNoKen = 204,
    TenshiCardKanameishiPress = 205,
    TenshiCardMunenMusou = 206,
    TenshiCardScarletWeatherRhapsody = 207
};

// Story records are the spell id plus a BattleDifficulty.
enum TenshiStorySpell {
    TenshiStorySkyStone = 0,
    TenshiStoryMotherEarth = 4,
    TenshiStoryEarthCalmingStone = 8,
    TenshiStoryWorldOverlook = 12,
    TenshiStoryScarletWeatherRhapsody = 16
};

// Actions the story controller selects for each story spell.
enum TenshiStoryAction {
    TenshiSkyStonePattern = 710,
    TenshiMotherEarthPattern = 720,
    TenshiEarthCalmingStonePattern = 731,
    TenshiWorldOverlookPattern = 740,
    TenshiScarletWeatherRhapsodyPattern = 771
};

// Object actions, named after the move that spawns them.
enum TenshiObjectAction {
    TenshiObjectShotB = 800,
    TenshiObjectShotC = 801,
    TenshiObjectUnlistedSkill = 807,
    TenshiObjectKongiNoKen = 810,
    TenshiObjectSixQuakes = 811,
    TenshiObjectPunishmentPillar = 815,
    TenshiObjectHisouNoIkou = 820,
    TenshiObjectHeavenEarthPress = 821,
    TenshiObjectScarletThoughtSword = 824,
    TenshiObjectHisouNoKenA = 825,
    TenshiObjectHisouNoKenB = 848,
    TenshiObjectFujouDojouNoKen = 850,
    TenshiObjectHisouHiHisouNoKen = 851,
    TenshiObjectTendouZehiNoKen = 852,
    TenshiObjectSenyuuKourakuNoKen = 853,
    TenshiObjectTenkeiKishouNoKen = 854,
    TenshiObjectKanameishiPress = 855,
    TenshiObjectMunenMusou = 856,
    TenshiObjectScarletWeatherRhapsody = 857,
    TenshiStoryObjectSkyStone = 900,
    TenshiStoryObjectEarthCalmingStone = 920,
    TenshiStoryObjectWorldOverlook = 930,
    TenshiStoryObjectScarletWeatherRhapsody = 940
};

// Rows of storyspell.csv: four difficulties for each of her five spells.
enum TenshiStoryRecord {
    TenshiStoryRecordWorldOverlookLast = 15,
    TenshiStoryRecordScarletWeatherFirst = 16,
    TenshiStoryRecordScarletWeatherLast = 19
};

// Later stages, unselected alternates and event actions of the story patterns.
enum TenshiStoryStageAction {
    TenshiEarthCalmingStoneAlternatePattern = 730,
    TenshiWorldOverlookFollowUp = 741,
    TenshiScarletWeatherRhapsodyTerrainStage = 750,
    TenshiStoryCrashLanding = 780,
    TenshiStoryQuakeStrike = 781,
    TenshiStoryHeldQuakeStrike = 782,
    TenshiStoryCameraRise = 788
};

// Scenario commands only this fighter's handler implements.
enum TenshiStoryCommand {
    TenshiStoryCommandLowCameraStart = 130,
    TenshiStoryCommandWaitLowCamera = 131,
    TenshiStoryCommandCameraRise = 132,
    TenshiStoryCommandQuake = 133,
    TenshiStoryCommandCrashLanding = 134,
    TenshiStoryCommandQuakeStrike = 135,
    TenshiStoryCommandWaitQuakeStrike = 136,
    TenshiStoryCommandHeldQuakeStrike = 137,
    TenshiStoryCommandWaitHeldQuakeStrike = 138,
    TenshiStoryCommandResumeEffect = 139
};

} // namespace th105

// The Shot C ring keeps each stone's angle on the ring in a fourth float after
// the three spawn words. The spawner uses it and does not pass it on.
enum { RingAngle = 3 };
