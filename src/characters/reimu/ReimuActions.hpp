#pragma once

#include "characters/FighterCommandBits.hpp"

namespace th105 {

// Names follow data/csv/reimu/spellcard.csv and storyspell.csv; docs/ACTION_IDS.md
// lists the Japanese originals.

// Skill action = 500 + 20 * slot + 5 * variant, plus a FighterSkillForm.
// Skill card 100 + 4 * variant + slot selects the variant.
enum ReimuSkillAction {
    ReimuSkillHakureiAmulet = 500, // 236
    ReimuSkillYoukaiBuster = 505, // 236
    ReimuSkillSpreadAmulet = 510, // 236
    ReimuSkillKeiseijin = 520, // 214
    ReimuSkillKeibakujin = 525, // 214
    ReimuSkillJoochijin = 530, // 214
    ReimuSkillAkuuketsu = 540, // 421
    ReimuSkillFuumaAkuuketsu = 545, // 421
    ReimuSkillSetsunaAkuuketsu = 550, // 421
    ReimuSkillShoutenkyaku = 560, // 623
    ReimuSkillShouchiShoutenkyaku = 565 // 623
};

// Spell card 200 + n is action 600 + n; add SpellAirborne for the air form.
enum ReimuSpellAction {
    ReimuSpellMusouMyouju = 600,
    ReimuSpellMusouFuuin = 601,
    ReimuSpellHappouKibakujin = 606,
    ReimuSpellMeijuAntou = 608,
    ReimuSpellOnmyouHougyoku = 609,
    ReimuSpellOnmyouKishinGyoku = 610,
    ReimuSpellTenhaFuujinkyaku = 614,
    ReimuSpellMusouTensei = 619
};

// Hand record ids of the spell cards.
enum ReimuSpellCard {
    ReimuCardMusouMyouju = 200,
    ReimuCardMusouFuuin = 201,
    ReimuCardHappouKibakujin = 206,
    ReimuCardMeijuAntou = 208,
    ReimuCardOnmyouHougyoku = 209,
    ReimuCardOnmyouKishinGyoku = 210,
    ReimuCardTenhaFuujinkyaku = 214,
    ReimuCardMusouTensei = 219
};

// Story records are the spell id plus a BattleDifficulty.
enum ReimuStorySpell {
    ReimuStoryYakuyokeKigan = 0,
    ReimuStoryOdoruOnmyouDama = 4,
    ReimuStoryNijuuDaiKekkai = 8,
    ReimuStoryShinreiHouju = 12,
    ReimuStoryKyoukaiMiko = 16
};

// Actions the story controller selects for each story spell.
enum ReimuStoryAction {
    ReimuYakuyokeKiganPatternA = 710,
    ReimuYakuyokeKiganPatternB = 711,
    ReimuOdoruOnmyouDamaPattern = 720,
    ReimuNijuuDaiKekkaiPattern = 730,
    ReimuShinreiHoujuPattern = 740,
    ReimuKyoukaiMikoPattern = 760
};

} // namespace th105
