#pragma once

namespace th105 {

// Key for the last selected source path, not a query of the playing stream.

unsigned int __cdecl current_bgm_path_key();
extern "C" void __cdecl load_bgm_source(const char *path);
extern "C" void __cdecl play_bgm(const char *path);
void __cdecl transition_bgm(const char *path, int duration_ms, bool handoff_playback);
} // namespace th105
