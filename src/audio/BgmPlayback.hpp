#pragma once

namespace th105 {

extern "C" void __cdecl load_bgm_source(const char *path);
extern "C" void __cdecl play_bgm(const char *path);
void __cdecl transition_bgm(const char *path, int duration_ms, bool handoff_playback);

} // namespace th105
