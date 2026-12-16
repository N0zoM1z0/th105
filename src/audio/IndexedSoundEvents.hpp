#pragma once

namespace th105 {

extern unsigned g_indexed_event_handles[128];
void __cdecl dispatch_indexed_event(unsigned index);

} // namespace th105
