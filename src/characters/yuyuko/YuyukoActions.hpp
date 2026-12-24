#pragma once

#include "characters/FighterCommandBits.hpp"

namespace th105 {

// Names follow data/csv/yuyuko/spellcard.csv and storyspell.csv; docs/ACTION_IDS.md
// lists the Japanese originals.

// Skill action = 500 + 20 * slot + 5 * variant, plus a FighterSkillForm.
// Skill card 100 + 4 * variant + slot selects the variant.
enum YuyukoSkillAction {
    YuyukoSkillYuukochou = 500,        // 214
    YuyukoSkillKoushiNoRei = 505,      // 214
    YuyukoSkillSphereBloom = 510,      // 214
    YuyukoSkillMishouNoHikari = 520,   // 236
    YuyukoSkillAgehaYari = 525,        // 236
    YuyukoSkillShikkaiHoukou = 540,    // 421
    YuyukoSkillYuureiNoKanmitsu = 545, // 421
    YuyukoSkillKochouYumeNoMai = 560,  // 623
    YuyukoSkillSakasaByoubu = 565      // 623
};

// Indices into skill_levels: command slot + 4 * form, so the levels of
// one command's forms are 4 apart.
enum YuyukoSkillLevel {
    YuyukoLevelYuukochou = 0,
    YuyukoLevelMishouNoHikari = 1,
    YuyukoLevelShikkaiHoukou = 2,
    YuyukoLevelKochouYumeNoMai = 3,
    YuyukoLevelKoushiNoRei = 4,
    YuyukoLevelAgehaYari = 5,
    YuyukoLevelYuureiNoKanmitsu = 6,
    YuyukoLevelSakasaByoubu = 7,
    YuyukoLevelSphereBloom = 8,
    YuyukoLevelSlot1Form2 = 9 // no card name established
};

// Spell card 200 + n is action 600 + n; add SpellAirborne for the air form.
enum YuyukoSpellAction {
    YuyukoSpellGhastlyDream = 600,
    YuyukoSpellYomotsuHirasaka = 601,
    YuyukoSpellMujuNoYume = 602,
    YuyukoSpellKashoNoEimin = 603,
    YuyukoSpellGensoukyouYomigaeri = 604,
    YuyukoSpellMujuPromissoryNote = 605,
    YuyukoSpellChouNoHane = 606,
    YuyukoSpellAgehaShisou = 607,
    YuyukoSpellYuugaYuugatou = 608,
    YuyukoSpellUnlisted210 = 610, // no card
    YuyukoSpellUnlisted211 = 611, // no card
    YuyukoSpellUnlisted212 = 612, // no card
    YuyukoSpellUnlisted213 = 613, // no card
    YuyukoSpellUnlisted215 = 615  // no card
};

// Hand record ids of the spell cards.
enum YuyukoSpellCard {
    YuyukoCardGhastlyDream = 200,
    YuyukoCardYomotsuHirasaka = 201,
    YuyukoCardMujuNoYume = 202,
    YuyukoCardKashoNoEimin = 203,
    YuyukoCardGensoukyouYomigaeri = 204,
    YuyukoCardMujuPromissoryNote = 205,
    YuyukoCardChouNoHane = 206,
    YuyukoCardAgehaShisou = 207,
    YuyukoCardYuugaYuugatou = 208
};

// Story records are the spell id plus a BattleDifficulty.
enum YuyukoStorySpell {
    YuyukoStoryMeikaiMysterySpot = 0,
    YuyukoStoryChouNoHane = 4,
    YuyukoStoryShishiteDaidanen = 8
};

// Actions the story controller selects for each story spell.
enum YuyukoStoryAction {
    YuyukoMeikaiMysterySpotPattern = 710,
    YuyukoChouNoHanePatternA = 720,
    YuyukoChouNoHanePatternB = 725,
    YuyukoChouNoHanePatternC = 726,
    YuyukoShishiteDaidanenPattern = 730
};

// Object actions, named after the move that spawns them.
enum YuyukoObjectAction {
    YuyukoObjectShotB = 800,
    YuyukoObjectShotC = 801,
    YuyukoObjectUnlistedSkill = 807,
    YuyukoObjectKochouYumeNoMaiA = 808,
    YuyukoObjectYuukochou = 810,
    YuyukoObjectKoushiNoRei = 811,
    YuyukoObjectSphereBloom = 812,
    YuyukoObjectMishouNoHikari = 815,
    YuyukoObjectAgehaYari = 816,
    YuyukoObjectShikkaiHoukou = 820,
    YuyukoObjectYuureiNoKanmitsu = 821,
    YuyukoObjectKochouYumeNoMaiB = 825,
    YuyukoObjectSakasaByoubu = 826,
    YuyukoObjectMelee = 848,
    YuyukoObjectGhastlyDream = 850,
    YuyukoObjectYomotsuHirasaka = 851,
    YuyukoObjectMujuNoYume = 852,
    YuyukoObjectKashoNoEimin = 853,
    YuyukoObjectGensoukyouYomigaeri = 854,
    YuyukoObjectMujuPromissoryNote = 855,
    YuyukoObjectChouNoHane = 856,
    YuyukoObjectAgehaShisou = 857,
    YuyukoObjectYuugaYuugatou = 858,
    YuyukoStoryObjectMeikaiMysterySpot = 900,
    YuyukoStoryObjectChouNoHane = 901,
    YuyukoStoryObjectChouNoHaneChild = 902
};

} // namespace th105
