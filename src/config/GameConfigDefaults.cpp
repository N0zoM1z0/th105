#include "GameConfig.hpp"
#include "characters/FighterCommandBits.hpp"

extern template std::string &std::string::assign(const char *, size_t);
extern template void std::deque<std::string>::_Tidy();

namespace th105 {

GameConfig::GameConfig()
{
    profile_filenames[0].assign("Profile1P.dat", sizeof("Profile1P.dat") - 1);
    profile_filenames[1].assign("Profile2P.dat", sizeof("Profile2P.dat") - 1);
    server_port = 10800;
    remote_address[0] = 192;
    remote_address[1] = 168;
    remote_address[2] = 0;
    remote_address[3] = 1;
    remote_port = 10800;
    connect_history.clear();
    volume_bgm = 100;
    volume_se = 100;
    unused_option_first = true;
    unused_option_second = true;
    unused_option_third = true;
    unused_option_value = 1;
    difficulty = DifficultyNormal;
    fullscreen = false;
    auto_save_replay = false;
}

GameConfig g_game_config;

} // namespace th105
