#include "ScoreData.hpp"

#include "battle/GameMode.hpp"
#include "input/InputSelection.hpp"

#include <stddef.h>
#include <vector>

namespace th105 {

typedef char ScoreSequenceRecord_size[sizeof(ObservedRecord24) == 0x18 ? 1 : -1];
typedef char ScoreSequenceRange_size[
    sizeof(std::vector<ObservedRecord24>) == 0x10 ? 1 : -1];
typedef char ScoreSequenceCount_offset[
    offsetof(ObservedRecord24, story_card_attempts) == 0x0c ? 1 : -1];

void ScoreData::record_story_card_attempt(
    int player_character, int opponent_character, int record_id)
{
    if (get_game_mode() != GAME_MODE_STORY || get_session_setup_option() == SESSION_REPLAY_PLAYBACK)
        return;

    for (std::vector<ObservedRecord24>::iterator record =
             records[player_character].begin();
         record != records[player_character].end();
         ++record) {
        if (record->key_00 == opponent_character && record->key_08 == record_id) {
            ++record->story_card_attempts;
            return;
        }
    }
}

} // namespace th105
