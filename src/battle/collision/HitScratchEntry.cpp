#include "Collision.hpp"
#include "battle/info/InfoComboRuntime.hpp"

template __declspec(noinline) void std::deque<th105::InfoComboEntry>::clear();

namespace th105 {

void HitExchangeIndexedEntry::reset_info_manager_indexed_entry()
{
    reset_state = 10;
    unknown_18 = 0;
    unknown_10 = 0;
    reset_flag = 0;
    reinterpret_cast<std::deque<InfoComboEntry> *>(owned_tail)->clear();
}

} // namespace th105
