#include "InputStateTableUpdate.cpp"
#include "InputCluster.hpp"

#include <cstring>

signed char CInputManagerCluster::get_active_source() const
{
    return contributing_source_id;
}

namespace th105 {

void __stdcall clear_input_key_list_storage(std::vector<unsigned char> *storage);

InputStateTableStorage::InputStateTableStorage()
{
}

void InputStateTableStorage::reset_input_state_table()
{
    std::memset(key_counters, 0, sizeof(key_counters));
    clear_input_key_list_storage(&tracked_keys);
    shift_down = 0;
    alt_down = 0;
    control_down = 0;
}

void InputStateTableStorage::set_input_state_table_entry(unsigned char key, bool state)
{
    key_counters[key] = state;
}

bool InputStateTableStorage::is_initial_press(
    unsigned char key,
    bool require_shift,
    bool require_alt,
    bool require_control) const
{
    if (key_counters[key] != 1)
        return false;
    if (require_shift && !shift_down)
        return false;
    if (require_alt && !alt_down)
        return false;
    if (require_control && !control_down)
        return false;
    return true;
}

} // namespace th105
