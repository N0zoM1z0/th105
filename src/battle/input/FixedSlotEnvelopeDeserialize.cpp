#include "input/ReplayStorage.hpp"
#include "assets/FileReader.hpp"

namespace th105 {

// At most 20 cards per deck and 2^30 control words.
bool ReplayStorageSlot::read(CFileReader *reader)
{
    unsigned payload_count;
    for (int side = 0; side < 2; ++side) {
        reader->read(&character_keys[side], 1);
        reader->read(&palettes[side], 1);
        reader->read(&payload_count, 4);
        if (payload_count > 0x14)
            return false;
        for (unsigned index = 0; index < payload_count; ++index) {
            unsigned short card;
            reader->read(&card, 2);
            decks[side].push_back(card);
        }
        reader->read(&player_indices[side], 1);
        reader->read(&fighter_categories[side], 1);
        reader->read(&combo_buttons[side], 1);
    }
    reader->read(&difficulty, 1);
    reader->read(&stage, 1);
    reader->read(&bgm_id, 1);
    reader->read(&seed, 4);
    reader->read(&payload_count, 4);
    controls.clear();
    if (payload_count > 0x40000000)
        return false;
    for (unsigned index = 0; index < payload_count; ++index) {
        unsigned short word;
        reader->read(&word, 2);
        controls.push_back(word);
    }
    return true;
}

} // namespace th105
