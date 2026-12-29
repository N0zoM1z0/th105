#include "FileList.hpp"
#include "input/ReplayStorage.hpp"
#include "input/Input.hpp"
#include "ui/replay/ReplayHeaderVersion.hpp"
#include <windows.h>

extern template __declspec(noinline) std::string &std::string::assign(const char *, std::size_t);
extern template __declspec(noinline) std::string &std::string::assign(const std::string &,
                                                                      std::size_t, std::size_t);

namespace th105 {

extern const char replay_list_pattern[] = "Replay/*.rep";
extern const char replay_extension_pattern[] = "*.rep";
extern const char replay_directory_name[] = "Replay";

CReplayList::CReplayList()
{
    search_pattern.assign(replay_list_pattern, 12);
    search_pattern.assign(replay_extension_pattern, 5);
    std::string &directory = browse_directory.assign(replay_directory_name, 6);
    root_directory.assign(directory, 0, std::string::npos);
    label_byte_limit = 96;
    browse_subdirectories = 1;
}

unsigned int CReplayList::format_item(std::string *output,
                                      std::deque<std::string>::iterator current)
{
    std::string value = *current;
    unsigned int index = current - rows.begin();
    if (directory_flags[index]) {
        output->append("<color 40FF40>", 14);
        output->append(value, 0, -1);
        output->append("</color>", 8);
    } else {
        char path[260];
        wsprintfA(path, "%s/%s", browse_directory.c_str(), value.c_str());
        if (get_replay_storage()->read_header_code(path) != get_current_replay_header_code()) {
            output->append("<color 404040>", 14);
            trim_item_text(&value);
            output->append(value, 0, -1);
            output->append("</color>", 8);
        } else {
            trim_item_text(&value);
            output->append(value, 0, -1);
        }
    }
    return value.size();
}

} // namespace th105
