#pragma once

namespace th105 {
unsigned long __stdcall pending_worker_entry(void *context);
unsigned long __stdcall released_worker_entry(void *context);
} // namespace th105
