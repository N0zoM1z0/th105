#include "ui/menu/ResultMenu.hpp"
#include "ui/profile/ProfileDeckResourceLifetime.hpp"
#include "config/ScoreData.hpp"
#include <deque>
#include <string>
#include <vector>
#include <stdio.h>
extern "C" const char result_empty_row_format[] = "<color 808080>"
    "\x81\x48\x81\x48\x81\x48\x81\x48\x81\x48\x81\x48\x81\x48"
    "\x81\x48\x81\x48\x81\x48\x81\x48\x81\x48\x81\x48</color>";
extern "C" const char result_row_format[] = "%-38s %s  %03d/%03d  Time %02d.%02d";

namespace th105 {
typedef char ResultRecordSize[sizeof(StoryCardResultRecord) == 24 ? 1 : -1];

void ResultList::populate()
{
    rows.clear();
    row_text_copies.clear();
    opponent_characters.clear();
    practice_card_ids.clear();
    // The menu populates each character's list once; the original does not
    // clear practice_difficulties here.

    // On x86 each word is a one-letter, NUL-terminated difficulty label.
    unsigned short difficulty_labels[4] = {'E', 'N', 'H', 'L'};
    SpellCardResources card_names;
    int loaded_opponent = 15;
    for (unsigned index = 0;
         index < get_score_data()->story_card_results[player_character].size();
         ++index) {
        StoryCardResultRecord &record =
            get_score_data()->story_card_results[player_character][index];
        if (record.opponent_character != loaded_opponent) {
            loaded_opponent = record.opponent_character;
            card_names.load_character_card_resources(loaded_opponent, 1, 0);
        }

        SpellCardRecord *spell =
            card_names.find_local_then_common_spell_record(record.record_id);
        if (spell) {
            char row[1024];
            if (record.story_card_attempts != 0) {
                sprintf_s(row, sizeof(row), result_row_format, spell->name.c_str(),
                    reinterpret_cast<char *>(difficulty_labels + record.difficulty),
                    record.story_card_clears, record.story_card_attempts,
                    record.best_remaining_frames / 60,
                    record.best_remaining_frames * 100 / 60 % 100);
                practice_card_ids.push_back(static_cast<unsigned short>(record.record_id));
            } else {
                sprintf_s(row, sizeof(row), result_empty_row_format);
                practice_card_ids.push_back(unseen_card);
            }

            rows.push_back(std::string(row));
            row_text_copies.push_back(std::string(row));
            opponent_characters.push_back(loaded_opponent);
            practice_difficulties.push_back(record.difficulty);
        }
    }
    card_names.clear_spell_entries();
    finalize();
}

} // namespace th105
