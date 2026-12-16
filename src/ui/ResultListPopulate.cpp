// Complete JP1.06a ResultList population, with native containers and real
// per-append string temporaries. This pointer-only view is never allocated.
#include "ui/ResultMenu.hpp"
#include "ui/ProfileDeckResourceLifetime.hpp"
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
 rows_004.clear();indices_b8.clear();labels_cc.clear();metadata_f4.clear();
 unsigned short languages[4]={'E','N','H','L'};
 ProfileDeckResourceGroupNative20 names;
 int loaded_character=15;
 for(unsigned index=0;index<get_score_data()->records_198[character_id_b4].size();++index) {
  ObservedRecord24 &record=get_score_data()->records_198[character_id_b4][index];
  if(record.key_00!=loaded_character) {
   loaded_character=record.key_00;
   names.load_spell_csv_via_32e20(loaded_character,1,0);
  }
  SpellRecordView *spell=names.find_local_then_common_spell_record(record.key_08);
  if(spell) {
   char row[1024];
   if(record.sequence_result_count_0c!=0) {
    sprintf_s(row,sizeof(row),result_row_format,spell->name_00.c_str(),
     reinterpret_cast<char *>(languages+record.difficulty_04),record.update_count_10,record.sequence_result_count_0c,
     record.maximum_observed_14/60,record.maximum_observed_14*100/60%100);
    metadata_f4.push_back(static_cast<unsigned short>(record.key_08));
   } else {
    sprintf_s(row,sizeof(row),result_empty_row_format);
    metadata_f4.push_back(-1);
   }
   rows_004.push_back(std::string(row));
   indices_b8.push_back(std::string(row));
   labels_cc.push_back(loaded_character);
   values_e0.push_back(record.difficulty_04);
  }
 }
 names.clear_spell_entries();
 finalize();
}
}
