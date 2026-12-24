#pragma once

namespace th105 {

// MatchSetup::stage and g_battle_stage. The number picks data/background/bgNN;
// the names come from the select screen's bg_nameNN pictures.
enum StageId {
    StageCollapsedShrine = 0, // the Hakurei Shrine after the earthquake
    StageForestOfMagic = 1,
    StageGenbuRavine = 2,
    StageYoukaiMountain = 3,
    StageSeaOfClouds = 4,
    StageBhavaAgra = 5,
    StageAboveTheSky = 6, // Tenshi's last story spell; not selectable
    StageHakureiShrine = 10,
    StageKirisameMagicShop = 11,
    StageScarletClockTower = 12,
    StageForestOfDolls = 13,
    StageScarletLibrary = 14,
    StageNetherworld = 15,
    StageScarletLobby = 16,
    StageHakugyokurouGarden = 17,
    StageBambooForest = 18,
    StageRandom = 99 // first row of the select screen
};

// MatchSetup::bgm_id, which picks data/bgm/stNN.ogg. Tunes used by one
// character's matches carry that character's name.
enum BattleBgmId {
    BgmCollapsedShrine = 0,
    BgmForestOfMagic = 1,
    BgmGenbuRavine = 2,
    BgmYoukaiMountain = 3,
    BgmIku = 4,
    BgmTenshi = 5,
    BgmReimu = 10,
    BgmMarisa = 11,
    BgmSakuya = 12,
    BgmAlice = 13,
    BgmYoumu = 14,
    BgmPatchouli = 15,
    BgmYuyuko = 16,
    BgmRemilia = 17,
    BgmYukari = 18,
    BgmSuika = 19,
    BgmUdonge = 20,
    BgmAya = 21,
    BgmKomachi = 22,
    BgmRandom = 99,
    BgmNone = -1
};

} // namespace th105
