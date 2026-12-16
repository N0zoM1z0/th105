// Original JP1.06a configuration save at 0x00427390.
// See docs/GAME_CONFIG_SAVE_SOURCE_2026_11_01.md.
#include "assets/FileReader.hpp"
#include "GameConfig.hpp"
#include <string>
#include <deque>
#include <stddef.h>
namespace th105 {
int __cdecl get_current_replay_header_code();
void GameConfig::save_427390()
{
    CFileWriter writer("config.dat");
    unsigned version = get_current_replay_header_code();
    writer.write(&version, sizeof(version));
    unsigned length;
    for (int i=0;i<2;++i) {
        length = profile_paths_00[i].size() > 260 ? 260 : profile_paths_00[i].size();
        writer.write(&length, sizeof(length));
        if (length != 0)
            writer.write(profile_paths_00[i].c_str(), length);
    }
    writer.write(&timeout_38, sizeof(timeout_38));
    for (int i=0;i<4;++i)
        writer.write(&values_3c[i], sizeof(values_3c[i]));
    writer.write(&timeout_44, sizeof(timeout_44));
    unsigned count = recent_entries_48.size() > 10 ? 10 : recent_entries_48.size();
    writer.write(&count, sizeof(count));
    for (unsigned i=0;i<count;++i) {
        length = recent_entries_48[i].size() > 1024 ? 1024 : recent_entries_48[i].size();
        writer.write(&length, sizeof(length));
        if (length != 0)
            writer.write(recent_entries_48[i].c_str(), length);
    }
    writer.write(&flag_5c,1);
    writer.write(&flag_5d,1);
    writer.write(&flag_5e,1);
    writer.write(&mode_60,4);
    writer.write(&default_game_type_64,4);
    writer.write(&volume_bgm_68,4);
    writer.write(&volume_se_6c,4);
    writer.write(&flag_70,1);
    writer.write(&continue_flag_71,1);
}
}
