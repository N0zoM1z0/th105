#pragma once

namespace th105 {

// Shared sounds (data/se/NNN.wav) whose role is clear from every caller.
// Other indices stay numeric.
enum SystemSound {
    SystemSoundCursor = 39,
    SystemSoundConfirm = 40,
    SystemSoundCancel = 41,
    SystemSoundWeatherChange = 53,
    SystemSoundPeerJoined = 57,
};

extern unsigned g_indexed_event_handles[128];
void __cdecl dispatch_indexed_event(unsigned index);

} // namespace th105
