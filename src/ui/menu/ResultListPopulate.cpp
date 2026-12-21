// Complete JP1.06a ResultList population, with native containers and real
// per-append string temporaries.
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
 rows.clear();indices.clear();characters.clear();spell_cards.clear();
 unsigned short languages[4]={'E','N','H','L'};
 SpellCardResources names;
 int loaded_character=15;
 for(unsigned index=0;index<get_score_data()->story_card_results[character_id_b4].size();++index) {
  StoryCardResultRecord &record=get_score_data()->story_card_results[character_id_b4][index];
  if(record.opponent_character!=loaded_character) {
   loaded_character=record.opponent_character;
   names.load_character_card_resources(loaded_character,1,0);
  }
  SpellCardRecord *spell=names.find_local_then_common_spell_record(record.record_id);
  if(spell) {
   char row[1024];
   if(record.story_card_attempts!=0) {
    sprintf_s(row,sizeof(row),result_row_format,spell->name.c_str(),
     reinterpret_cast<char *>(languages+record.difficulty),record.story_card_clears,record.story_card_attempts,
     record.best_remaining_frames/60,record.best_remaining_frames*100/60%100);
    spell_cards.push_back(static_cast<unsigned short>(record.record_id));
   } else {
    sprintf_s(row,sizeof(row),result_empty_row_format);
    spell_cards.push_back(-1);
   }
   rows.push_back(std::string(row));
   indices.push_back(std::string(row));
   characters.push_back(loaded_character);
   difficulties.push_back(record.difficulty);
  }
 }
 names.clear_spell_entries();
 finalize();
}
}
