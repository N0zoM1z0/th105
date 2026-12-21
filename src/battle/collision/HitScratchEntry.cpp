#include "Collision.hpp"
#include "battle/info/InfoComboRuntime.hpp"

template __declspec(noinline) void std::deque<th105::ComboLabel>::clear();

namespace th105 {

void ComboCounter::reset_combo()
{
    slide_in = 10;
    visible_frames = 0;
    shown_hits = 0;
    reported_modifier_mask = 0;
    labels.clear();
}

} // namespace th105
