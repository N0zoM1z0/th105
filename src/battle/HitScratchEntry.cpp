#include "Collision.hpp"
#include "InfoComboRuntime.hpp"

template __declspec(noinline) void std::deque<th105::InfoComboEntry>::clear();

namespace th105 {

void HitExchangeIndexedEntry::reset_info_manager_indexed_entry()
{
    reset_state_14 = 10;
    unknown_18 = 0;
    unknown_10 = 0;
    reset_flag_1c = 0;
    reinterpret_cast<std::deque<InfoComboEntry> *>(owned_tail_20)->clear();
}

} // namespace th105
