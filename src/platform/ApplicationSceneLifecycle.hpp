#pragma once

namespace th105 {
extern "C" void __cdecl application_commit_pending_scene();
extern "C" unsigned long __stdcall bootstrap_scene_thread(void *);
} // namespace th105
