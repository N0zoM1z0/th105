#include <string.h>
#include "ConnectConfigFile.hpp"
#include "ui/connect/ConnectConfigFile.hpp"
#include <windows.h>

namespace th105 {

extern "C" const char connect_config_file[] = "configex.ini";
extern "C" const char connect_config_section[] = "network";

IniFile g_configex_ini;
typedef char
    ConnectConfigIniView_path_buffer_size[sizeof(((IniFile *)0)->path_buffer) == 260 ? 1 : -1];

bool IniFile::has_file(const char *path)
{
    GetCurrentDirectoryA(260, path_buffer);
    strcat_s(path_buffer, 260, "/");
    strcat_s(path_buffer, 260, path);
    const unsigned long attributes = GetFileAttributesA(path_buffer);
    if (attributes != 0xffffffffu && (attributes & 0x10u) == 0)
        return true;
    return false;
}

unsigned int IniFile::read_uint(const char *section, const char *key)
{
    return GetPrivateProfileIntA(section, key, -1, path_buffer);
}

unsigned long IniFile::read_string(const char *section, const char *key, char *output,
                                   unsigned long size)
{
    return GetPrivateProfileStringA(section, key, "", output, size, path_buffer);
}

} // namespace th105
