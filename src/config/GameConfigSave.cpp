// Original JP1.06a configuration save at 0x00427390.
// See docs/GAME_CONFIG_SAVE_SOURCE_2026_11_01.md.
#include "assets/FileReader.hpp"
#include "GameConfig.hpp"
#include <string>
#include <deque>
#include <stddef.h>
namespace th105 {
int __cdecl get_current_replay_header_code();
void GameConfig::save_config()
{
    CFileWriter writer("config.dat");
    unsigned version = get_current_replay_header_code();
    writer.write(&version, sizeof(version));
    unsigned length;
    for (int i=0;i<2;++i) {
        length = profile_filenames[i].size() > 260 ? 260 : profile_filenames[i].size();
        writer.write(&length, sizeof(length));
        if (length != 0)
            writer.write(profile_filenames[i].c_str(), length);
    }
    writer.write(&server_port, sizeof(server_port));
    for (int i=0;i<4;++i)
        writer.write(&remote_address[i], sizeof(remote_address[i]));
    writer.write(&remote_port, sizeof(remote_port));
    unsigned count = connect_history.size() > 10 ? 10 : connect_history.size();
    writer.write(&count, sizeof(count));
    for (unsigned i=0;i<count;++i) {
        length = connect_history[i].size() > 1024 ? 1024 : connect_history[i].size();
        writer.write(&length, sizeof(length));
        if (length != 0)
            writer.write(connect_history[i].c_str(), length);
    }
    writer.write(&unused_option_first,1);
    writer.write(&unused_option_second,1);
    writer.write(&unused_option_third,1);
    writer.write(&unused_option_value,4);
    writer.write(&difficulty,4);
    writer.write(&volume_bgm,4);
    writer.write(&volume_se,4);
    writer.write(&fullscreen,1);
    writer.write(&auto_save_replay,1);
}
}
