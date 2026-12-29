#include "ScoreData.hpp"

#include "battle/GameMode.hpp"
#include "input/InputSelection.hpp"

#include <vector>

namespace th105 {

void ScoreData::record_story_card_clear(int player_character, int opponent_character, int record_id,
                                        int remaining_frames)
{
    if (get_game_mode() != GAME_MODE_STORY ||
        get_session_replay_option() == SESSION_REPLAY_PLAYBACK) {
        return;
    }

    for (std::vector<StoryCardResultRecord>::iterator record =
             story_card_results[player_character].begin();
         record != story_card_results[player_character].end(); ++record) {
        if (record->opponent_character == opponent_character && record->record_id == record_id) {
            ++record->story_card_clears;
            if (remaining_frames > record->best_remaining_frames) {
                record->best_remaining_frames = remaining_frames;
            }
            return;
        }
    }
}

} // namespace th105
