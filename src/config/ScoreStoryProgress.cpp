#include "config/ScoreData.hpp"
#include "input/InputSelection.hpp"

namespace th105 {

void ScoreData::refresh_story_progress_42e3f0()
{
    int completed = 0;
    for (int i = 0; i < 15; ++i) {
        if (event_columns_08[i])
            ++completed;
    }

    if (event_columns_08[0])
        primary_available_1c[5] = 1;
    if (event_columns_08[1])
        primary_available_1c[3] = 1;
    if (event_columns_08[5])
        primary_available_1c[8] = 1;
    if (event_columns_08[1] && event_columns_08[2])
        primary_available_1c[6] = 1;
    if (event_columns_08[0] && event_columns_08[2])
        primary_available_1c[4] = 1;
    if (event_columns_08[5])
        primary_available_1c[12] = 1;
    if (event_columns_08[0] && event_columns_08[3])
        primary_available_1c[10] = 1;
    if (completed >= 7) {
        primary_available_1c[7] = 1;
        primary_available_1c[11] = 1;
        primary_available_1c[9] = 1;
    }
    if (completed >= 13)
        primary_available_1c[13] = 1;
    if (event_columns_08[13])
        primary_available_1c[14] = 1;
    if (event_columns_08[14])
        flags_04 |= 0x100u;

    secondary_indices_6c.clear();
    primary_indices_5c.clear();

    for (int i = 0; i < 15; ++i) {
        if (primary_available_1c[i])
            primary_indices_5c.push_back(i);
        if (secondary_available_30[i])
            secondary_indices_6c.push_back(i);
    }

    if (primary_indices_5c.size() == 0) {
        primary_available_1c[0] = 1;
        primary_available_1c[1] = 1;
        primary_available_1c[2] = 1;
        for (int i = 0; i < 15; ++i) {
            if (primary_available_1c[i])
                primary_indices_5c.push_back(i);
        }
    }

    if (secondary_indices_6c.size() == 0) {
        for (int i = 0; i < 13; ++i) {
            secondary_available_30[i] = 1;
            secondary_indices_6c.push_back(i);
        }
    }
}

void ScoreData::record_story_event_42e750(
    int event_id, int selected_column)
{
    if (get_session_setup_option() == 2)
        return;
    if (get_network_session() != 0)
        return;

    flags_04 |= 1u << selected_column;
    if (event_id == 14)
        flags_04 |= 0x100u;
    event_columns_08[event_id] |=
        static_cast<unsigned char>(1u << selected_column);
    secondary_available_30[13] = 1;
    secondary_available_30[14] = 1;
    refresh_story_progress_42e3f0();
    persist_42d3f0();
}

} // namespace th105
