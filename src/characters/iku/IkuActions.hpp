#pragma once

#include "characters/FighterCommandBits.hpp"

namespace th105 {

// Names follow data/csv/iku/spellcard.csv and storyspell.csv; docs/ACTION_IDS.md
// lists the Japanese originals.

// Skill action = 500 + 20 * slot + 5 * variant, plus a FighterSkillForm.
// Skill card 100 + 4 * variant + slot selects the variant.
enum IkuSkillAction {
    IkuSkillRyuugyoStrike = 500,      // 236
    IkuSkillRyuujinStrike = 505,      // 236
    IkuSkillSlot0Form2 = 510,         // no card
    IkuSkillHagoromoWater = 520,      // 623
    IkuSkillHagoromoWind = 525,       // 623
    IkuSkillRyuugyoWrath = 540,       // 2N2
    IkuSkillRyuujinWrath = 545,       // 2N2
    IkuSkillStaticHomingBullet = 560, // 214
    IkuSkillRyuujinLightning = 565,   // 214
    IkuSkillDragonEye = 570           // 214
};

// Indices into skill_levels: command slot + 4 * form, so the levels of
// one command's forms are 4 apart.
enum IkuSkillLevel {
    IkuLevelRyuugyoStrike = 0,
    IkuLevelHagoromoWater = 1,
    IkuLevelRyuugyoWrath = 2,
    IkuLevelStaticHomingBullet = 3,
    IkuLevelRyuujinStrike = 4,
    IkuLevelHagoromoWind = 5,
    IkuLevelRyuujinWrath = 6,
    IkuLevelRyuujinLightning = 7,
    IkuLevelSlot0Form2 = 8, // no card name established
    IkuLevelDragonEye = 11
};

// Spell card 200 + n is action 600 + n; add SpellAirborne for the air form.
enum IkuSpellAction {
    IkuSpellRaikoDan = 600,
    IkuSpellRyuugyoDrill = 601,
    IkuSpellElekiRyuuguu = 602,
    IkuSpellKouryuuBreath = 603,
    IkuSpellUnlisted205 = 605, // no card
    IkuSpellThunderFishSwarm = 606,
    IkuSpellHagoromoSky = 607,
    IkuSpellUnlisted208 = 608, // no card
    IkuSpellThunderThornfish = 609,
    IkuSpellRyuuguuMessengerSwarm = 610,
    IkuSpellUnlisted211 = 611, // no card
    IkuSpellUnlisted212 = 612, // no card
    IkuSpellUnlisted213 = 613, // no card
    IkuSpellUnlisted215 = 615  // no card
};

// Hand record ids of the spell cards.
enum IkuSpellCard {
    IkuCardRaikoDan = 200,
    IkuCardRyuugyoDrill = 201,
    IkuCardElekiRyuuguu = 202,
    IkuCardKouryuuBreath = 203,
    IkuCardUnlisted205 = 205, // no card
    IkuCardThunderFishSwarm = 206,
    IkuCardHagoromoSky = 207,
    IkuCardUnlisted208 = 208, // no card
    IkuCardThunderThornfish = 209,
    IkuCardRyuuguuMessengerSwarm = 210
};

// Story records are the spell id plus a BattleDifficulty.
enum IkuStorySpell {
    IkuStoryDragonEyes = 0,
    IkuStoryKaminariHome = 4,
    IkuStoryThunderThornfish = 8,
    IkuStoryThunderGarden = 12
};

// Actions the story controller selects for each story spell.
enum IkuStoryAction {
    IkuDragonEyesPattern = 710,
    IkuKaminariHomePattern = 720,
    IkuThunderThornfishPattern = 730,
    IkuThunderGardenPattern = 740
};

// Object actions, named after the move that spawns them.
enum IkuObjectAction {
    IkuObjectShotB = 800,
    IkuObjectShotC = 801,
    IkuObjectShot2C = 802,
    IkuObjectUnlistedSkill = 807,
    IkuObjectRyuugyoStrike = 810,
    IkuObjectHagoromoWaterA = 811,
    IkuObjectRyuugyoWrath = 812,
    IkuObjectStaticHomingBullet = 813,
    IkuObjectHagoromoWaterB = 815,
    IkuObjectHagoromoWind = 816,
    IkuObjectRyuujinWrath = 817,
    IkuObjectRyuujinLightning = 818,
    IkuObjectDragonEye = 823,
    IkuObjectRaikoDan = 850,
    IkuObjectRyuugyoDrill = 851,
    IkuObjectElekiRyuuguu = 852,
    IkuObjectKouryuuBreath = 853,
    IkuObjectThunderFishSwarm = 856,
    IkuObjectThunderThornfish = 859,
    IkuObjectRyuuguuMessengerSwarm = 860,
    IkuStoryObjectSpiralDescent = 898,
    IkuObjectMelee = 899,
    IkuStoryObjectDragonEyes = 900,
    IkuStoryObjectKaminariHome = 910,
    IkuStoryObjectThunderThornfish = 920,
    IkuStoryObjectThunderGarden = 930
};

// Reached from another move or a special input; no card table names them.
enum IkuFollowUpAction { IkuShot4C = 417 };

// Later stages, unselected alternates and event actions of the story patterns.
enum IkuStoryStageAction { IkuStorySpiralDescent = 780 };

// Scenario commands only this fighter's handler implements.
enum IkuStoryCommand {
    IkuStoryCommandSpiralDescent = 130,
    IkuStoryCommandDescentStage1 = 131,
    IkuStoryCommandDescentStage3 = 132,
    IkuStoryCommandClearWeather = 133,
    IkuStoryCommandRevealBackdrop = 134,
    IkuStoryCommandRestoreBackdrop = 135,
    IkuStoryCommandPatrolFromLeft = 138,
    IkuStoryCommandPatrolFromRight = 139
};

} // namespace th105
