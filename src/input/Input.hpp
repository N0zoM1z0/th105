#pragma once
#include "input/InputSelection.hpp"

class CInputManager;
class CInputManagerCluster;

namespace th105 {
struct HoldCounters;
struct ReplayStorage;

// 0x0043B020 and 0x0043B030: the input every menu reads, merged from all
// devices, and its counters.
// The replay storage: it records the match and plays replays back.

} // namespace th105

class CInputManagerCluster;
namespace th105 {
struct ReplayStorage;

CInputManagerCluster *get_combined_menu_input();
ReplayStorage *__cdecl get_player2_input();
} // namespace th105
