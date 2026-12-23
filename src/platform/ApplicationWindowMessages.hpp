#pragma once

#include <windows.h>

struct HWND__;
namespace th105 {
extern "C" LRESULT __stdcall application_window_proc(HWND__ *, UINT, WPARAM, LPARAM);
} // namespace th105
