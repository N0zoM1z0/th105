#include "GameConfig.hpp"

extern template std::string &std::string::assign(const char *, size_t);
extern template void std::deque<std::string>::_Tidy();

namespace th105 {

GameConfig::GameConfig()
{
    profile_paths_00[0].assign("Profile1P.dat", sizeof("Profile1P.dat") - 1);
    profile_paths_00[1].assign("Profile2P.dat", sizeof("Profile2P.dat") - 1);
    timeout_38 = 10800;
    values[0] = 192;
    values[1] = 168;
    values[2] = 0;
    values[3] = 1;
    timeout_44 = 10800;
    recent_entries.clear();
    volume_bgm = 100;
    volume_se = 100;
    flag_5c = true;
    flag_5d = true;
    flag_5e = true;
    mode_60 = 1;
    difficulty = 1;
    flag_70 = false;
    continue_flag = false;
}

GameConfig g_game_config;

} // namespace th105
