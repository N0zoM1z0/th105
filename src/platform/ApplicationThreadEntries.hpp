#pragma once

namespace th105 {
extern "C" unsigned long __stdcall bootstrap_control_thread(void *);
extern "C" unsigned long __stdcall bootstrap_graphics_thread(void *);
extern "C" unsigned long __stdcall bootstrap_scene_creation_thread(void *);
} // namespace th105
