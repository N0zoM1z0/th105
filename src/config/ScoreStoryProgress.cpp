#include "characters/CharacterIds.hpp"
#include "config/ScoreData.hpp"
#include "battle/GameMode.hpp"
#include "input/InputSelection.hpp"

namespace th105 {

void ScoreData::refresh_story_progress()
{
    int completed = 0;
    for (int i = 0; i < 15; ++i) {
        if (story_clear_difficulty_bits[i])
            ++completed;
    }

    if (story_clear_difficulty_bits[0])
        story_route_available[5] = 1;
    if (story_clear_difficulty_bits[1])
        story_route_available[3] = 1;
    if (story_clear_difficulty_bits[5])
        story_route_available[8] = 1;
    if (story_clear_difficulty_bits[1] && story_clear_difficulty_bits[2])
        story_route_available[6] = 1;
    if (story_clear_difficulty_bits[0] && story_clear_difficulty_bits[2])
        story_route_available[4] = 1;
    if (story_clear_difficulty_bits[5])
        story_route_available[12] = 1;
    if (story_clear_difficulty_bits[0] && story_clear_difficulty_bits[3])
        story_route_available[10] = 1;
    if (completed >= 7) {
        story_route_available[7] = 1;
        story_route_available[11] = 1;
        story_route_available[9] = 1;
    }
    if (completed >= 13)
        story_route_available[13] = 1;
    if (story_clear_difficulty_bits[13])
        story_route_available[14] = 1;
    if (story_clear_difficulty_bits[14])
        story_progress_flags |= FINAL_STORY_ROUTE_CLEARED;

    reward_character_ids.clear();
    available_story_route_ids.clear();

    for (int i = 0; i < 15; ++i) {
        if (story_route_available[i])
            available_story_route_ids.push_back(i);
        if (arcade_reward_available[i])
            reward_character_ids.push_back(i);
    }

    if (available_story_route_ids.size() == 0) {
        story_route_available[0] = 1;
        story_route_available[1] = 1;
        story_route_available[2] = 1;
        for (int i = 0; i < 15; ++i) {
            if (story_route_available[i])
                available_story_route_ids.push_back(i);
        }
    }

    if (reward_character_ids.size() == 0) {
        for (int i = 0; i < 13; ++i) {
            arcade_reward_available[i] = 1;
            reward_character_ids.push_back(i);
        }
    }
}

void ScoreData::record_story_clear(
    int scenario_id, int difficulty)
{
    if (get_session_setup_option() == SESSION_REPLAY_PLAYBACK)
        return;
    if (get_network_session() != 0)
        return;

    story_progress_flags |= 1u << difficulty;
    if (scenario_id == CharacterTenshi)
        story_progress_flags |= FINAL_STORY_ROUTE_CLEARED;
    story_clear_difficulty_bits[scenario_id] |=
        static_cast<unsigned char>(1u << difficulty);
    arcade_reward_available[CharacterIku] = 1;
    arcade_reward_available[CharacterTenshi] = 1;
    refresh_story_progress();
    save();
}

} // namespace th105
