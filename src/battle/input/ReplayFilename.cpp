#include <windows.h>
#include "battle/GameMode.hpp"
#include "input/ReplayStorage.hpp"
#include "ui/connect/ConnectConfigFile.hpp"
#include "assets/FileReader.hpp"
#include <string>
#include <ctime>
#include "battle/scenario/ScenarioEventNameResolver.hpp"

namespace th105 {

// The replay's path: configex.ini's [replay] patterns, or the date, time
// and characters; a number is appended until the name is unused.
int ReplayStorage::build_filename(char *out, const char *first, const char *second)
{
    std::string directory("Replay");
    std::string name("");
    std::string suffix(".rep");
    bool use_default = true;
    char buffer[260];
    if (g_configex_ini.has_file("configex.ini")) {
        if (header.game_mode == GAME_MODE_STORY)
            expand_pattern(&name, "file_story", first, second);
        else
            expand_pattern(&name, "file_vs", first, second);
        if (!name.empty())
            use_default = false;
        expand_pattern(&directory, "dir", first, second);
        if (directory.empty()) {
            directory = "Replay";
        } else {
            directory = "Replay/" + directory;
            CreateDirectoryA(directory.c_str(), 0);
        }
    }
    if (use_default) {
        __time64_t now;
        struct tm local;
        _time64(&now);
        _localtime64_s(&local, &now);
        if (header.game_mode == GAME_MODE_STORY) {
            wsprintfA(buffer, "replay/%02d%02d%02d_%02d%02d_%s_story", local.tm_year % 100,
                      local.tm_mon + 1, local.tm_mday, local.tm_hour, local.tm_min,
                      character_key_to_name(slots[0].character_keys[0]));
        } else {
            ReplayStorageSlot *slot = &slots[0];
            const char *other = character_key_to_name(slots[0].character_keys[1]);
            wsprintfA(buffer, "replay/%02d%02d%02d_%02d%02d_%s_%s", local.tm_year % 100,
                      local.tm_mon + 1, local.tm_mday, local.tm_hour, local.tm_min,
                      character_key_to_name(slot->character_keys[0]), other);
        }
        name = buffer;
    }
    name = directory + "/" + name;
    int index = 0;
    for (;;) {
        wsprintfA(out, "%s%s", name.c_str(), suffix.c_str());
        CFileReader file(out);
        if (!file.is_open())
            break;
        wsprintfA(buffer, "_%d.rep", index);
        suffix = buffer;
        ++index;
    }
    return 0;
}
} // namespace th105

#include <mbstring.h>
#include <vector>
namespace th105 {
void ReplayStorage::expand_pattern(std::string *out, const char *key, const char *first,
                                   const char *second)
{
    if (_mbschr(reinterpret_cast<const unsigned char *>(out->c_str()), '/') ||
        _mbschr(reinterpret_cast<const unsigned char *>(out->c_str()), '\\')) {
        *out = "";
        return;
    }
    __time64_t now;
    struct tm local;
    char buffer[260];
    _time64(&now);
    _localtime64_s(&local, &now);
    g_configex_ini.read_string("replay", key, buffer, 260);
    *out = buffer;
    std::string::size_type pos;
    while ((pos = out->find("%d1", 0, 3)) != std::string::npos) {
        wsprintfA(buffer, "%02d%02d%02d", local.tm_year % 100, local.tm_mon + 1, local.tm_mday);
        out->replace(pos, 3, buffer);
    }
    while ((pos = out->find("%d2", 0, 3)) != std::string::npos) {
        wsprintfA(buffer, "%02d%02d", local.tm_mon + 1, local.tm_mday);
        out->replace(pos, 3, buffer);
    }
    while ((pos = out->find("%t1", 0, 3)) != std::string::npos) {
        wsprintfA(buffer, "%02d%02d%02d", local.tm_hour, local.tm_min, local.tm_sec);
        out->replace(pos, 3, buffer);
    }
    while ((pos = out->find("%t2", 0, 3)) != std::string::npos) {
        wsprintfA(buffer, "%02d%02d", local.tm_hour, local.tm_min);
        out->replace(pos, 3, buffer);
    }
    if (first) {
        while ((pos = out->find("%p1", 0, 3)) != std::string::npos)
            out->replace(pos, 3, first);
    }
    if (second && header.game_mode != GAME_MODE_STORY) {
        while ((pos = out->find("%p2", 0, 3)) != std::string::npos)
            out->replace(pos, 3, second);
    }
    while ((pos = out->find("%c1", 0, 3)) != std::string::npos) {
        if (header.game_mode == GAME_MODE_STORY) {
            wsprintfA(buffer, "%s_story", character_key_to_name(slots[0].character_keys[0]));
            out->replace(pos, 3, buffer);
        } else {
            out->replace(pos, 3, character_key_to_name(slots[0].character_keys[0]));
        }
    }
    if (header.game_mode != GAME_MODE_STORY) {
        while ((pos = out->find("%c2", 0, 3)) != std::string::npos)
            out->replace(pos, 3, character_key_to_name(slots[0].character_keys[1]));
    }
}
} // namespace th105
