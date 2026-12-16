#pragma once

#include <deque>
#include <stddef.h>
#include <string>

namespace th105 {

struct GameConfig {
    GameConfig();

    // VC8's anonymous-struct extension initializes both views and generates
    // cleanup for both. The pair and array share the same two string records.
    union {
        struct {
            std::string primary_profile_00;
            std::string secondary_profile_1c;
        };
        struct {
            std::string profile_paths_00[2];
        };
    };
    int timeout_38;
    unsigned short values_3c[4];
    int timeout_44;
    std::deque<std::string> recent_entries_48;
    unsigned char flag_5c;
    unsigned char flag_5d;
    unsigned char flag_5e;
    int mode_60;
    int default_game_type_64;
    int volume_bgm_68;
    int volume_se_6c;
    unsigned char flag_70;
    unsigned char continue_flag_71;

    unsigned char load_config_427800();
    void save_427390();
};

typedef char GameConfigLayout[
    offsetof(GameConfig, profile_paths_00) == 0x00 &&
    offsetof(GameConfig, secondary_profile_1c) == 0x1c &&
    offsetof(GameConfig, timeout_38) == 0x38 &&
    offsetof(GameConfig, values_3c) == 0x3c &&
    offsetof(GameConfig, timeout_44) == 0x44 &&
    offsetof(GameConfig, recent_entries_48) == 0x48 &&
    offsetof(GameConfig, flag_5c) == 0x5c &&
    offsetof(GameConfig, mode_60) == 0x60 &&
    offsetof(GameConfig, default_game_type_64) == 0x64 &&
    offsetof(GameConfig, volume_bgm_68) == 0x68 &&
    offsetof(GameConfig, flag_70) == 0x70 &&
    sizeof(GameConfig) == 0x74 ? 1 : -1];

extern GameConfig g_game_config;
GameConfig *get_game_config();

} // namespace th105
