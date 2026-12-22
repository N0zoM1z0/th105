#pragma once

namespace th105 {

// Shared sounds (data/se/NNN.wav) named by what their callers use them for.
// Other indices stay numeric.
enum SystemSound {
    SystemSoundGuard = 20,
    SystemSoundWrongStanceGuard = 21,
    SystemSoundImpact = 22,
    SystemSoundSpellDeclare = 23,
    SystemSoundSwingLight = 27,
    SystemSoundSwingMedium = 28,
    SystemSoundSwingHeavy = 29,
    SystemSoundLand = 30,
    SystemSoundDash = 31,
    SystemSoundCursor = 39,
    SystemSoundConfirm = 40,
    SystemSoundCancel = 41,
    SystemSoundKnockoutBurst = 44,
    SystemSoundOrbRestored = 47,
    SystemSoundWeatherChange = 53,
    SystemSoundSpiritualStrike = 55,
    SystemSoundCardEffect = 56,
    SystemSoundPeerJoined = 57,
    SystemSoundRainWeather = 100,
    SystemSoundSunshowerWeather = 101,
    SystemSoundWindWeather = 104,
    SystemSoundHailWeather = 105,
};

extern unsigned g_indexed_event_handles[128];
void __cdecl dispatch_indexed_event(unsigned index);

} // namespace th105
