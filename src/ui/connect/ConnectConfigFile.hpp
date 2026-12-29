#pragma once

namespace th105 {

// An INI file in the current directory: has_file records its path and
// the reads use it. Every caller opens configex.ini.
struct IniFile {
    char path_buffer[260];

    bool has_file(const char *path);
    unsigned int read_uint(const char *section, const char *key);
    unsigned long read_string(const char *section, const char *key, char *output,
                              unsigned long size);
};

extern IniFile g_configex_ini;

extern "C" const char connect_config_file[];
extern "C" const char connect_config_section[];
} // namespace th105
