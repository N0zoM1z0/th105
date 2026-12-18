#pragma once

#include <stddef.h>
#include <vector>
#include <map>
#include <set>
#include <string>

namespace th105 {

struct ObservedRecord24 {
    int key_00;
    int difficulty_04;
    int key_08;
    int sequence_result_count;
    int update_count;
    int maximum_observed;

    ObservedRecord24()
        : sequence_result_count(0), update_count(0), maximum_observed(0) {}
};

struct ObservedRecordRange16 {
    unsigned char unknown_00[0x04];
    ObservedRecord24 *begin;
    ObservedRecord24 *end;
    ObservedRecord24 *capacity;
};

struct ScoreData {
    ScoreData();
    bool contains_bgm_path(const char *path);
    void publish_bgm_path(const char *path);
    bool load_42f6f0();
    void persist_42d3f0();
    void initialize_defaults_42ed70();
    void refresh_story_progress_42e3f0();
    void record_story_event_42e750(int event_id, int selected_column);
    bool select_story_display_name(int character_key, std::string *output);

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
    std::vector<ObservedRecord24> records[20];

    void record_sequence_result_42c060(
        int range_selector,
        int key_00,
        int key_08);
    void update_observed_record_statistics(
        int range_selector,
        int key_00,
        int key_08,
        int observed_value);
};

typedef char ScoreData_music_offset[
    offsetof(ScoreData, music_paths) == 0x44 ? 1 : -1];
typedef char ScoreData_common_counts_offset[
    offsetof(ScoreData, common_counts) == 0x9c ? 1 : -1];
typedef char ScoreData_character_counts_offset[
    offsetof(ScoreData, character_counts) == 0xa8 ? 1 : -1];
typedef char ScoreData_records_offset[
    offsetof(ScoreData, records) == 0x198 ? 1 : -1];
typedef char ScoreData_record_vector_size[
    sizeof(std::vector<ObservedRecord24>) == 0x10 ? 1 : -1];

extern ScoreData g_score_data;
ScoreData *get_score_data();

} // namespace th105
