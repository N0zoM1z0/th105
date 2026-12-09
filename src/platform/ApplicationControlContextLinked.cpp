// LTCG context for the control thread: its entry and the control loop, in a
// link that also compiles the bootstrap root (which owns the thread-handle
// methods and passes the entry to CreateThread).
#define TH105_BATTLE_THREAD_RUNTIME_ELSEWHERE
#include "ApplicationThreadEntries.cpp"
#include "ApplicationControlWorker.cpp"
