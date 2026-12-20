#include "config/ScoreData.hpp"
#include "battle/GameMode.hpp"
#include "input/InputSelection.hpp"

namespace th105 {

void ScoreData::refresh_story_progress()
{
    int completed = 0;
    for (int i = 0; i < 15; ++i) {
        if (event_columns[i])
            ++completed;
    }

    if (event_columns[0])
        primary_available[5] = 1;
    if (event_columns[1])
        primary_available[3] = 1;
    if (event_columns[5])
        primary_available[8] = 1;
    if (event_columns[1] && event_columns[2])
        primary_available[6] = 1;
    if (event_columns[0] && event_columns[2])
        primary_available[4] = 1;
    if (event_columns[5])
        primary_available[12] = 1;
    if (event_columns[0] && event_columns[3])
        primary_available[10] = 1;
    if (completed >= 7) {
        primary_available[7] = 1;
        primary_available[11] = 1;
        primary_available[9] = 1;
    }
    if (completed >= 13)
        primary_available[13] = 1;
    if (event_columns[13])
        primary_available[14] = 1;
    if (event_columns[14])
        flags_04 |= 0x100u;

    secondary_indices.clear();
    primary_indices.clear();

    for (int i = 0; i < 15; ++i) {
        if (primary_available[i])
            primary_indices.push_back(i);
        if (secondary_available[i])
            secondary_indices.push_back(i);
    }

    if (primary_indices.size() == 0) {
        primary_available[0] = 1;
        primary_available[1] = 1;
        primary_available[2] = 1;
        for (int i = 0; i < 15; ++i) {
            if (primary_available[i])
                primary_indices.push_back(i);
        }
    }

    if (secondary_indices.size() == 0) {
        for (int i = 0; i < 13; ++i) {
            secondary_available[i] = 1;
            secondary_indices.push_back(i);
        }
    }
}

void ScoreData::record_story_event(
    int event_id, int selected_column)
{
    if (get_session_setup_option() == SESSION_REPLAY_PLAYBACK)
        return;
    if (get_network_session() != 0)
        return;

    flags_04 |= 1u << selected_column;
    if (event_id == 14)
        flags_04 |= 0x100u;
    event_columns[event_id] |=
        static_cast<unsigned char>(1u << selected_column);
    secondary_available[13] = 1;
    secondary_available[14] = 1;
    refresh_story_progress();
    persist_42d3f0();
}

} // namespace th105
