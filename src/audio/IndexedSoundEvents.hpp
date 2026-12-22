#pragma once

namespace th105 {

// Shared sounds (data/se/NNN.wav) named by what their callers use them for.
// A name taken from an effect means that effect plays it.
enum SystemSound {
    SystemSoundHitA = 1,
    SystemSoundGuard = 20,
    SystemSoundWrongStanceGuard = 21,
    SystemSoundImpact = 22,
    SystemSoundSpellDeclare = 23,
    SystemSoundCounter = 25,
    SystemSoundWeatherOrbAbsorbed = 26,
    SystemSoundSwingLight = 27,
    SystemSoundSwingMedium = 28,
    SystemSoundSwingHeavy = 29,
    SystemSoundLand = 30,
    SystemSoundDash = 31,
    SystemSoundGuardCancel = 35,
    SystemSoundGraze = 37,
    SystemSoundBorderCrash = 38,
    SystemSoundCursor = 39,
    SystemSoundConfirm = 40,
    SystemSoundCancel = 41,
    SystemSoundRecover = 43,
    SystemSoundKnockoutBurst = 44,
    SystemSoundShockwave = 45,
    SystemSoundOrbRestored = 47,
    SystemSoundStoryCardDefeat = 50,
    SystemSoundWeatherChange = 53,
    SystemSoundCardUse = 54,
    SystemSoundSpiritualStrike = 55,
    SystemSoundCardEffect = 56,
    SystemSoundPeerJoined = 57,
    SystemSoundCardCrash = 58,
    SystemSoundRainWeather = 100,
    SystemSoundSunshowerWeather = 101,
    SystemSoundWindWeather = 104,
    SystemSoundHailWeather = 105,
};

extern unsigned g_indexed_event_handles[128];
void __cdecl dispatch_indexed_event(unsigned index);

} // namespace th105
