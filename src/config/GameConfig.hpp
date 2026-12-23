#pragma once

#include <deque>
#include <stddef.h>
#include <string>

namespace th105 {

struct GameConfig {
    GameConfig();

    // An anonymous struct gives two views of the same two strings: a pair and an
    // array.
    union {
        struct {
            std::string player1_profile_filename;
            std::string player2_profile_filename;
        };
        struct {
            std::string profile_filenames[2];
        };
    };
    int server_port;
    unsigned short remote_address[4];
    int remote_port;
    std::deque<std::string> connect_history;
    unsigned char unused_option_first;
    unsigned char unused_option_second;
    unsigned char unused_option_third;
    int unused_option_value;
    int difficulty;
    int volume_bgm;
    int volume_se;
    unsigned char fullscreen;
    unsigned char auto_save_replay;

    unsigned char load_config();
    void save_config();
};

typedef char GameConfigLayout[offsetof(GameConfig, profile_filenames) == 0x00 &&
                                      offsetof(GameConfig, player1_profile_filename) == 0x00 &&
                                      offsetof(GameConfig, player2_profile_filename) == 0x1c &&
                                      offsetof(GameConfig, server_port) == 0x38 &&
                                      offsetof(GameConfig, remote_address) == 0x3c &&
                                      offsetof(GameConfig, remote_port) == 0x44 &&
                                      offsetof(GameConfig, connect_history) == 0x48 &&
                                      offsetof(GameConfig, unused_option_first) == 0x5c &&
                                      offsetof(GameConfig, unused_option_value) == 0x60 &&
                                      offsetof(GameConfig, difficulty) == 0x64 &&
                                      offsetof(GameConfig, volume_bgm) == 0x68 &&
                                      offsetof(GameConfig, fullscreen) == 0x70 &&
                                      offsetof(GameConfig, auto_save_replay) == 0x71 &&
                                      sizeof(GameConfig) == 0x74
                                  ? 1
                                  : -1];

extern GameConfig g_game_config;

GameConfig *get_game_config();
} // namespace th105
