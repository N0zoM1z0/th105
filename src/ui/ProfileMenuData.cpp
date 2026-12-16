#include "ProfileMenu.hpp"
#include "../platform/SystemUtilities.hpp"
#include "../assets/FileReader.hpp"

#include <string.h>

namespace th105 {


void ProfileMenuBaseData::normalize_profile_name()
{
    string_0b4.assign(string_098, 0, ~0u);
    string_0b4.erase(string_098.size() - 4, 4);

    unsigned int position = 0;
    while (position < string_0b4.size()) {
        position += g_module_path_text.extra_bytes(
            static_cast<unsigned char>(string_098[position])) + 1;
        if (position >= 16)
            string_0b4.erase(position, string_0b4.size() - position);
    }
}

} // namespace th105

extern "C" const char profile_directory_prefix[];

namespace th105 {

std::string __cdecl concatenate_profile_data_path(
    const char *prefix, const std::string &value);

bool ProfileMenuBaseData::save_to_profile(const char *path)
{
    std::string file_name;

    if (path != 0) {
        file_name.assign(path, strlen(path));
        string_098.assign(path, strlen(path));
    } else {
        if (string_098 == "")
            return false;
        file_name.assign(string_098, 0, ~0u);
    }

    normalize_profile_name();
    file_name.assign(
        concatenate_profile_data_path(profile_directory_prefix, file_name),
        0,
        ~0u);

    CFileWriter writer(file_name.c_str());
    if (!writer.is_open())
        return false;

    writer.write(&primary, sizeof(primary));
    writer.write(&secondary, sizeof(secondary));
    writer.write(&flag_13c, 1);
    writer.write(&flag_1a8, 1);

    for (int deck_index = 0; deck_index < 20; ++deck_index) {
        unsigned char count = static_cast<unsigned char>(decks_1ac[deck_index].size());
        writer.write(&count, 1);
        for (int item_index = 0; item_index < count; ++item_index)
            writer.write(&decks_1ac[deck_index].at(item_index), sizeof(unsigned short));
    }

    return true;
}

} // namespace th105
