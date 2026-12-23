#pragma once

#include <stddef.h>
#include <vector>
#include <map>
#include <set>
#include <string>

namespace th105 {

// Score persistence reads and writes this 24-byte row unchanged.
struct StoryCardResultRecord {
    int opponent_character;
    int difficulty;
    int record_id;
    int story_card_attempts;
    int story_card_clears;
    int best_remaining_frames;

    StoryCardResultRecord() : story_card_attempts(0), story_card_clears(0), best_remaining_frames(0)
    {
    }
};

typedef char StoryCardResultRecord_layout
    [sizeof(StoryCardResultRecord) == 0x18 &&
             offsetof(StoryCardResultRecord, opponent_character) == 0x00 &&
             offsetof(StoryCardResultRecord, difficulty) == 0x04 &&
             offsetof(StoryCardResultRecord, record_id) == 0x08 &&
             offsetof(StoryCardResultRecord, story_card_attempts) == 0x0c &&
             offsetof(StoryCardResultRecord, story_card_clears) == 0x10 &&
             offsetof(StoryCardResultRecord, best_remaining_frames) == 0x14
         ? 1
         : -1];

struct ScoreData {
    enum { FINAL_STORY_ROUTE_CLEARED = 0x100 };

    ScoreData();
    bool contains_bgm_path(const char *path);
    void publish_bgm_path(const char *path);
    bool load();
    void save();
    void initialize_defaults();
    void refresh_story_progress();
    void record_story_clear(int scenario_id, int difficulty);
    bool grant_card_reward(int character_key, std::string *name_out);

    unsigned char initialized;
    unsigned story_progress_flags;
    unsigned char story_clear_difficulty_bits[20];
    unsigned char story_route_available[20];
    unsigned char arcade_reward_available[20];
    std::set<unsigned> music_paths;
    std::set<unsigned> available_items;
    std::vector<int> available_story_route_ids;
    std::vector<int> reward_character_ids;
    std::vector<int> unused_route_ids;
    std::vector<int> unused_reward_ids;
    std::map<int, int> common_counts;
    std::map<int, int> character_counts[20];
    std::vector<StoryCardResultRecord> story_card_results[20];

    void record_story_card_attempt(int player_character, int opponent_character, int record_id);
    void record_story_card_clear(int player_character, int opponent_character, int record_id,
                                 int remaining_frames);
};

typedef char
    ScoreDataStoryProgressOffsets[offsetof(ScoreData, story_progress_flags) == 0x04 &&
                                          offsetof(ScoreData, story_clear_difficulty_bits) ==
                                              0x08 &&
                                          offsetof(ScoreData, story_route_available) == 0x1c &&
                                          offsetof(ScoreData, arcade_reward_available) == 0x30
                                      ? 1
                                      : -1];
typedef char ScoreData_music_offset[offsetof(ScoreData, music_paths) == 0x44 ? 1 : -1];
typedef char ScoreData_common_counts_offset[offsetof(ScoreData, common_counts) == 0x9c ? 1 : -1];
typedef char
    ScoreData_character_counts_offset[offsetof(ScoreData, character_counts) == 0xa8 ? 1 : -1];
typedef char ScoreData_records_offset[offsetof(ScoreData, story_card_results) == 0x198 ? 1 : -1];
typedef char
    ScoreData_record_vector_size[sizeof(std::vector<StoryCardResultRecord>) == 0x10 ? 1 : -1];

extern ScoreData g_score_data;

ScoreData *get_score_data();
} // namespace th105
