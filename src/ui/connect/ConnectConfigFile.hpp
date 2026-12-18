#pragma once

namespace th105 {

struct ConnectConfigIniView {
    char path_buffer[260];

    bool has_file(const char *path);
    unsigned int read_uint(const char *section, const char *key);
    unsigned long read_string(
        const char *section, const char *key, char *output, unsigned long size);
};

extern ConnectConfigIniView g_connect_config_ini;

} // namespace th105
