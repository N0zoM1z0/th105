#pragma once

namespace th105 {

void stop_bgm();
// Fade the current stream to silence and release the scene's handle.
void fade_bgm(int duration_ms, int delay_ms);
// Change the current stream's gain without retiring it.
void set_bgm_volume(int duration_ms, int gain_percent);

} // namespace th105
