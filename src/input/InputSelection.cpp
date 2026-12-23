#include "InputSelection.hpp"
#include "MenuInputRuntime.hpp"
#include "ui/profile/PlayerSlotRecord.hpp"
#include "input/InputSelection.hpp"

namespace th105 {

PlayerSlotRecord *get_player_slot_record(unsigned slot)
{
    return &g_player_slot_records[slot];
}

void invalidate_selected_input(unsigned slot)
{
    g_selected_inputs[slot] = 0;
    g_selected_input_sources[slot] = InputSourceNone;
}

CInputManager *get_selected_input(unsigned slot)
{
    return g_selected_inputs[slot];
}

HoldCounters *get_combined_menu_hold_counters()
{
    return &g_combined_menu_input.hold;
}

signed char get_selected_input_source(unsigned slot)
{
    return g_selected_input_sources[slot];
}

} // namespace th105
