// Preserve the real static object's constant-receiver construction context.
#include "platform/ApplicationInitialization.cpp"
#include "platform/ApplicationStartupOptions.cpp"
#include "platform/BattleThreadHandleRuntime.cpp"
#ifndef TH105_CRITICAL_SECTION_RUNTIME_ELSEWHERE
#include "engine/CriticalSectionWrapper.cpp"
#endif

namespace th105 {
ApplicationState g_application_state;
}
