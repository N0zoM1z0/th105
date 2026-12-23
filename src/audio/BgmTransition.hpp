#pragma once

namespace th105 {

// Fade the current stream to silence and release the scene's handle.
// Change the current stream's gain without retiring it.

void fade_bgm(int duration_ms, int delay_ms);
extern int g_bgm_handle;
void set_bgm_volume(int duration_ms, int gain_percent);
void stop_bgm();
} // namespace th105
