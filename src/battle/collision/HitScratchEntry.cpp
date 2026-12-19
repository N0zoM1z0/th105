#include "Collision.hpp"
#include "battle/info/InfoComboRuntime.hpp"

template __declspec(noinline) void std::deque<th105::InfoComboEntry>::clear();

namespace th105 {

void InfoShortRecord34Runtime::reset_combo()
{
    timer_14 = 10;
    progress = 0;
    previous_value = 0;
    active_mask = 0;
    entries_20.clear();
}

} // namespace th105
