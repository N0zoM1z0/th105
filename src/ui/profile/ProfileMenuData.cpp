#include "PlayerSlotRecord.hpp"
#include "platform/SystemUtilities.hpp"
#include "assets/FileReader.hpp"

#include <string.h>

extern "C" const char profile_directory_prefix[];

namespace th105 {

void PlayerSlotRecord::normalize_profile_name()
{
    display_name.assign(profile_filename, 0, ~0u);
    display_name.erase(profile_filename.size() - 4, 4);

    unsigned int position = 0;
    while (position < display_name.size()) {
        position += g_module_path_text.extra_bytes(
            static_cast<unsigned char>(profile_filename[position])) + 1;
        if (position >= 16)
            display_name.erase(position, display_name.size() - position);
    }
}

bool PlayerSlotRecord::save_to_profile(const char *path)
{
    std::string file_name;

    if (path != 0) {
        file_name.assign(path, strlen(path));
        profile_filename.assign(path, strlen(path));
    } else {
        if (profile_filename == "")
            return false;
        file_name.assign(profile_filename, 0, ~0u);
    }

    normalize_profile_name();
    file_name.assign(
        profile_directory_prefix + file_name,
        0,
        ~0u);

    CFileWriter writer(file_name.c_str());
    if (!writer.is_open())
        return false;

    writer.write(&primary, sizeof(primary));
    writer.write(&secondary, sizeof(secondary));
    writer.write(&input_link.direct_combo_buttons, 1);
    writer.write(&requested_input_source, 1);

    for (int deck_index = 0; deck_index < SAVED_DECK_SLOTS; ++deck_index) {
        unsigned char count = static_cast<unsigned char>(saved_decks[deck_index].size());
        writer.write(&count, 1);
        for (int item_index = 0; item_index < count; ++item_index)
            writer.write(&saved_decks[deck_index].at(item_index), sizeof(unsigned short));
    }

    return true;
}

} // namespace th105
