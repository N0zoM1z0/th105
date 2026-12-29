#pragma once
#include "input/InputSelection.hpp"

class CInputManager;
class CInputManagerCluster;

namespace th105 {
struct HoldCounters;
struct ReplayStorage;

// 0x0043B020: the input every menu reads, merged from all devices, with its
// hold counters.
CInputManagerCluster *get_combined_menu_input();
// 0x0043B030: the replay storage, which records matches and plays them back.
ReplayStorage *__cdecl get_replay_storage();

} // namespace th105
