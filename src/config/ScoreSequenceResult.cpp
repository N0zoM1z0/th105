#include "ScoreData.hpp"

#include "battle/GameMode.hpp"
#include "input/InputSelection.hpp"

#include <stddef.h>
#include <vector>

namespace th105 {

typedef char ScoreSequenceRecord_size[sizeof(StoryCardResultRecord) == 0x18 ? 1 : -1];
typedef char ScoreSequenceRange_size[sizeof(std::vector<StoryCardResultRecord>) == 0x10 ? 1 : -1];
typedef char ScoreSequenceCount_offset[offsetof(StoryCardResultRecord, story_card_attempts) == 0x0c
                                           ? 1
                                           : -1];

void ScoreData::record_story_card_attempt(int player_character, int opponent_character,
                                          int record_id)
{
    if (get_game_mode() != GAME_MODE_STORY ||
        get_session_replay_option() == SESSION_REPLAY_PLAYBACK)
        return;

    for (std::vector<StoryCardResultRecord>::iterator record =
             story_card_results[player_character].begin();
         record != story_card_results[player_character].end(); ++record) {
        if (record->opponent_character == opponent_character && record->record_id == record_id) {
            ++record->story_card_attempts;
            return;
        }
    }
}

} // namespace th105
