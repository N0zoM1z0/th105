#include "ScoreData.hpp"

#include "battle/GameMode.hpp"
#include "input/InputSelection.hpp"

#include <vector>

namespace th105 {

void ScoreData::update_observed_record_statistics(
    int range_selector,
    int key_00,
    int key_08,
    int observed_value)
{
    if (get_game_mode() != GAME_MODE_STORY || get_session_setup_option() == SESSION_REPLAY_PLAYBACK) {
        return;
    }

    for (std::vector<ObservedRecord24>::iterator record =
             records[range_selector].begin();
         record != records[range_selector].end();
         ++record) {
        if (record->key_00 == key_00 && record->key_08 == key_08) {
            ++record->update_count;
            if (observed_value > record->maximum_observed) {
                record->maximum_observed = observed_value;
            }
            return;
        }
    }
}

} // namespace th105
