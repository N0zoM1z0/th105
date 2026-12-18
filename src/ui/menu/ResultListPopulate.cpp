// Complete JP1.06a ResultList population, with native containers and real
// per-append string temporaries. This pointer-only view is never allocated.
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
typedef char ResultRecordSize[sizeof(ObservedRecord24) == 24 ? 1 : -1];

void ResultList::populate()
{
 rows.clear();indices.clear();labels.clear();metadata.clear();
 unsigned short languages[4]={'E','N','H','L'};
 ProfileDeckResourceGroupNative20 names;
 int loaded_character=15;
 for(unsigned index=0;index<get_score_data()->records[character_id_b4].size();++index) {
  ObservedRecord24 &record=get_score_data()->records[character_id_b4][index];
  if(record.key_00!=loaded_character) {
   loaded_character=record.key_00;
   names.load_spell_csv_via_32e20(loaded_character,1,0);
  }
  SpellRecordView *spell=names.find_local_then_common_spell_record(record.key_08);
  if(spell) {
   char row[1024];
   if(record.sequence_result_count!=0) {
    sprintf_s(row,sizeof(row),result_row_format,spell->name_00.c_str(),
     reinterpret_cast<char *>(languages+record.difficulty_04),record.update_count,record.sequence_result_count,
     record.maximum_observed/60,record.maximum_observed*100/60%100);
    metadata.push_back(static_cast<unsigned short>(record.key_08));
   } else {
    sprintf_s(row,sizeof(row),result_empty_row_format);
    metadata.push_back(-1);
   }
   rows.push_back(std::string(row));
   indices.push_back(std::string(row));
   labels.push_back(loaded_character);
   values.push_back(record.difficulty_04);
  }
 }
 names.clear_spell_entries();
 finalize();
}
}
