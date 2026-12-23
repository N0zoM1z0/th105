// Fills the music list from its CSV.
#include "ui/menu/MenuMusic.hpp"
#include "assets/CsvContext.hpp"
#include "config/ScoreData.hpp"

extern "C" const char music_csv_path[] = "data/csv/system/music.csv";

namespace th105 {
void MusicList::populate()
{
    rows.clear();
    paths.clear();
    titles.clear();
    CsvContext reader;
    reader.load(music_csv_path);
    do {
        std::string title, path;
        reader.next_string(path);
        paths.push_back(path);
        reader.next_string(title);
        if (get_score_data()->contains_bgm_path(path.c_str()))
            rows.push_back(title);
        else
            rows.push_back(std::string(
                "<color 808080>\x81\x48\x81\x48\x81\x48\x81\x48\x81\x48\x81\x48\x81\x48\x81\x48</color>"));
    } while (reader.advance_row());
    finalize();
}
}
