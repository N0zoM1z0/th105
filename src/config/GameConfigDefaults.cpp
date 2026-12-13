#include <deque>
#include <stddef.h>
#include <string>

extern template std::string &std::string::assign(const char *, size_t);
extern template void std::deque<std::string>::_Tidy();

namespace th105 {

struct GameConfigDefaultsView {
    GameConfigDefaultsView();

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
    int port_38;
    unsigned short address_3c[4];
    int port_44;
    std::deque<std::string> history_48;
    bool flag_5c;
    bool flag_5d;
    bool flag_5e;
    int mode_60;
    int default_game_type_64;
    int volume_bgm_68;
    int volume_se_6c;
    bool flag_70;
    bool flag_71;
};

typedef char GameConfigDefaultsLayout[
    offsetof(GameConfigDefaultsView, profile_paths_00) == 0x00 &&
    offsetof(GameConfigDefaultsView, secondary_profile_1c) == 0x1c &&
    offsetof(GameConfigDefaultsView, port_38) == 0x38 &&
    offsetof(GameConfigDefaultsView, address_3c) == 0x3c &&
    offsetof(GameConfigDefaultsView, port_44) == 0x44 &&
    offsetof(GameConfigDefaultsView, history_48) == 0x48 &&
    offsetof(GameConfigDefaultsView, flag_5c) == 0x5c &&
    offsetof(GameConfigDefaultsView, mode_60) == 0x60 &&
    offsetof(GameConfigDefaultsView, default_game_type_64) == 0x64 &&
    offsetof(GameConfigDefaultsView, volume_bgm_68) == 0x68 &&
    offsetof(GameConfigDefaultsView, flag_70) == 0x70 &&
    sizeof(GameConfigDefaultsView) == 0x74 ? 1 : -1];

GameConfigDefaultsView::GameConfigDefaultsView()
{
    profile_paths_00[0].assign("Profile1P.dat", sizeof("Profile1P.dat") - 1);
    profile_paths_00[1].assign("Profile2P.dat", sizeof("Profile2P.dat") - 1);
    port_38 = 10800;
    address_3c[0] = 192;
    address_3c[1] = 168;
    address_3c[2] = 0;
    address_3c[3] = 1;
    port_44 = 10800;
    history_48.clear();
    volume_bgm_68 = 100;
    volume_se_6c = 100;
    flag_5c = true;
    flag_5d = true;
    flag_5e = true;
    mode_60 = 1;
    default_game_type_64 = 1;
    flag_70 = false;
    flag_71 = false;
}

GameConfigDefaultsView g_game_config;

} // namespace th105
