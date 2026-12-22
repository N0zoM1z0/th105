#pragma once

// Action ids of the shared effect sets, named after their textures and the
// events that emit them.
namespace th105 {

// data/effect/effect.pat. Attack frames select the hit sparks by id.
enum CommonEffectId {
    CommonEffectHitA = 1, // four sizes
    CommonEffectHitB = 5, // eight
    CommonEffectHitC = 13, // two
    CommonEffectHitD = 15, // two
    CommonEffectWallImpact = 38,
    CommonEffectGuard = 50,
    CommonEffectWrongStanceGuard = 51,
    CommonEffectGraze = 52,
    CommonEffectBorderCrash = 53,
    CommonEffectCounterBanner = 54,
    CommonEffectGroundBound = 58,
    CommonEffectWallBound = 59,
    CommonEffectShockwaveAlternate = 60,
    CommonEffectRecover = 61,
    CommonEffectShockwave = 62,
    CommonEffectSuperJump = 63,
    CommonEffectStoryCardDefeatBanner = 64,
    CommonEffectUnusedBanner = 65,
    CommonEffectStoryDefeatBanner = 66,
    CommonEffectDefeatBanner = 67,
    CommonEffectStoryCardCrushBanner = 68,
    CommonEffectGuardCancel = 69,
    CommonEffectWeatherCardCancel = 70,
    CommonEffectCardUse = 71,
    CommonEffectRingA = 100,
    CommonEffectParticleA = 101,
    CommonEffectParticleB = 102,
    CommonEffectParticleC = 103,
    CommonEffectRingAAlternate = 104,
    CommonEffectRingB = 105,
    CommonEffectRingC = 106,
    CommonEffectComboLimit = 112,
    CommonEffectRecoverAlternate = 113,
    CommonEffectSpellCall = 115,
    CommonEffectDashLine = 123,
    CommonEffectDashLineAlternate = 124,
    CommonEffectDashRing = 125,
    CommonEffectDashBurst = 126,
    CommonEffectSmokeB = 127,
    CommonEffectSmokeA = 128,
    CommonEffectSmokeD = 129,
    CommonEffectLevel1 = 131,
    CommonEffectLevel2 = 132,
    CommonEffectLevel3 = 133,
    CommonEffectLevelMax = 134,
    CommonEffectWeatherCall = 135,
    CommonEffectWeatherCallAlternate = 136,
    CommonEffectComboLimitB = 137,
    CommonEffectSpiritualStrikeRing = 140,
    CommonEffectSpiritualStrikeAura = 141,
    CommonEffectSpiritualStrikeBanner = 142,
    CommonEffectFlashAuraGreen = 150,
    CommonEffectPowerAuraGreen = 151,
    CommonEffectGaugeCardFlash = 152,
    CommonEffectGaugeCardAura = 153,
    CommonEffectRepairCardFlash = 154,
    CommonEffectRepairCardAura = 155,
    CommonEffectCardCrash1 = 160,
    CommonEffectCardCrash2 = 161,
    CommonEffectCardCrash3 = 162,
    CommonEffectCardCrash4 = 163,
    CommonEffectCardCrash5 = 164,
    CommonEffectCardLevelUp = 165,
    CommonEffectBigOrb = 200,
    CommonEffectSmallOrb = 201,
    CommonEffectLight = 202,
    CommonEffectBigOrbAlternate = 300
};

// data/weather/effect/effect.pat, grouped by the weather that emits them.
enum WeatherEffectId {
    WeatherEffectSunny = 1,
    WeatherEffectDrizzle = 11,
    WeatherEffectHail = 41,
    WeatherEffectHeavyFog = 61,
    WeatherEffectSnow = 71,
    WeatherEffectSunshower = 81,
    WeatherEffectSprinkle = 91,
    WeatherEffectFirstHitBoost = 101,
    WeatherEffectWindAndRain = 111,
    WeatherEffectMountainVapor = 121,
    WeatherEffectRiverMist = 131,
    WeatherEffectTyphoon = 141,
    WeatherEffectStage05 = 151
};

// data/infoeffect/effect.pat shows weather k at First + Stride * k plus a part.
enum WeatherDisplayEffectId {
    WeatherDisplayFirst = 100,
    WeatherDisplayStride = 10
};

// How the current stage shows weather: in full, not at all, or with stage
// 05's own sky.
enum StageWeatherStyle {
    StageWeatherOpen = 0,
    StageWeatherSheltered = 1,
    StageWeatherStage05 = 2
};

} // namespace th105
