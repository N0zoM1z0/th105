#pragma once

#include <map>
#include <set>
#include <vector>

namespace th105 {

// Exact native field widths; original nominal record/class names are unknown.
struct ScoreDefaultRecord24 {
    int key_00, difficulty_04, key_08;
    int sequence_result_count, update_count, maximum_observed;
    ScoreDefaultRecord24() : sequence_result_count(0), update_count(0), maximum_observed(0) {}
};
// Bounded view;43E1A0 constructs20 map slots and20 record-vector slots.
// Original nominal type and full owner layout remain unknown.

} // namespace th105
