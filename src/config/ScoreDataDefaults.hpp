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
struct ScoreDataDefaultsView {
    unsigned char initialized;
    unsigned char unknown_01[3];
    unsigned flags_04;
    unsigned char event_columns[20];
    unsigned char primary_available[20];
    unsigned char secondary_available[20];
    std::set<unsigned> music_paths;
    std::set<unsigned> available_items;
    std::vector<int> primary_indices;
    std::vector<int> secondary_indices;
    std::vector<int> auxiliary_indices_7c;
    std::vector<int> auxiliary_indices_8c;
    std::map<int, int> common_counts;
    std::map<int, int> character_counts[20];
    std::vector<ScoreDefaultRecord24> records[20];
    void initialize_defaults_42ed70();
    bool load_42f6f0();
    void persist_42d3f0();
    void refresh_story_progress_42e3f0();
};
} // namespace th105
