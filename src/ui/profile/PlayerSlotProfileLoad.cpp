#include "PlayerSlotRecord.hpp"

#ifdef TH105_ARCHIVE_READER_ELSEWHERE
#include "assets/FileReader.hpp"
#else
#include "assets/FileReader.cpp"
#endif

#include <string.h>

namespace th105 {

bool PlayerSlotRecord::load_profile(const char *path)
{
    std::string profile_path(path);
    profile_path = "profile/" + profile_path;

    CFileReader reader(profile_path.c_str());
    if (!reader.is_open())
        return false;

    profile_filename.assign(path, strlen(path));
    normalize_profile_name();

    reader.read(&primary, sizeof(primary));
    reader.read(&secondary, sizeof(secondary));
    reader.read(&input_link.direct_combo_buttons, 1);
    reader.read(&requested_input_source, 1);

    for (int deck_index = 0; deck_index < SAVED_DECK_SLOTS; ++deck_index) {
        unsigned char count;
        reader.read(&count, 1);
        saved_decks[deck_index].clear();
        for (int index = 0; index < count; ++index) {
            unsigned short value = 0;
            saved_decks[deck_index].push_back(value);
            reader.read(&saved_decks[deck_index].back(), 2);
        }
    }

    return true;
}

typedef char PlayerSlotProfileFileReader_size_must_be_0x0c[
    sizeof(CFileReader) == 0x0C ? 1 : -1];
} // namespace th105
