#pragma once

#include "Input.hpp"
#include "battle/GameMode.hpp"
#include "input/InputSelectionInitialization.hpp"

namespace th105 {

struct CNetworkBase;
struct PlayerSlotRecord;

} // namespace th105

class CInputManager;
namespace th105 {
struct HoldCounters;
struct PlayerSlotRecord;

HoldCounters *get_combined_menu_hold_counters();
PlayerSlotRecord *get_player_slot_record(unsigned slot);
CInputManager *get_selected_input(unsigned slot);
signed char get_selected_input_source(unsigned slot);
void invalidate_selected_input(unsigned slot);
} // namespace th105
