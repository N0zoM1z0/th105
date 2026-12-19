#include "input/ReplayStorage.hpp"
#include "assets/FileReader.hpp"

namespace th105 {

// The replay file record of one match.
void ReplayStorageSlot::write(CFileWriter *writer)
{
    unsigned payload_count;
    for (int side = 0; side < 2; ++side) {
        writer->write(&character_keys[side], 1);
        writer->write(&palettes[side], 1);
        payload_count = decks[side].size();
        writer->write(&payload_count, 4);
        std::deque<unsigned short>::iterator value = decks[side].begin();
        std::deque<unsigned short>::iterator end = decks[side].end();
        for (; value != end; ++value) {
            writer->write(&*value, 2);
        }
        writer->write(&player_indices[side], 1);
        writer->write(&categories[side], 1);
        writer->write(&combo_buttons[side], 1);
    }
    writer->write(&difficulty, 1);
    writer->write(&stage, 1);
    writer->write(&bgm_id, 1);
    writer->write(&seed, 4);
    payload_count = controls.size();
    writer->write(&payload_count, 4);
    std::deque<unsigned short>::iterator value = controls.begin();
    std::deque<unsigned short>::iterator end = controls.end();
    for (; value != end; ++value) {
        writer->write(&*value, 2);
    }
}

} // namespace th105
