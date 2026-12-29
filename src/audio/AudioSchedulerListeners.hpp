#pragma once

namespace th105 {
void *__cdecl create_audio_scheduler_listener_event();
int __stdcall wait_audio_scheduler_listener_event(void *);
} // namespace th105
