// JP1.06a MusicList population: real CSV/string/deque lifetimes and locked label.
#include "ui/MenuMusic.hpp"
#include "assets/CsvContext.hpp"
#include "config/ScoreData.hpp"

extern "C" const char music_csv_path[] = "data/csv/system/music.csv";

namespace th105 {
void MusicList::populate()
{
 rows_004.clear();
 paths_b4.clear();
 titles_c8.clear();
 CsvContext reader;
 reader.load(music_csv_path);
 do {
  std::string title,path;
  reader.next_string(path);
  paths_b4.push_back(path);
  reader.next_string(title);
  if(get_score_data()->contains_bgm_path(path.c_str()))
   rows_004.push_back(title);
  else
   rows_004.push_back(std::string("<color 808080>\x81\x48\x81\x48\x81\x48\x81\x48\x81\x48\x81\x48\x81\x48\x81\x48</color>"));
 } while(reader.advance_row());
 finalize();
}
}
