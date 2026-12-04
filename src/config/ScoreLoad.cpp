#include "ScoreDataDefaults.hpp"
#include "ScoreBuffer.hpp"
#include "assets/PlainFileReader.hpp"

namespace th105 {
unsigned __cdecl decode_score_payload_406890(const unsigned char *, unsigned, unsigned char *, unsigned);
bool ScoreDataDefaultsView::load_42f6f0()
{
    PlainFileReader file("score.dat");
    if (file.handle == 0) {
        initialize_defaults_42ed70();
        return false;
    }
    ScoreBuffer decoded(0x80000);
    ScoreBuffer encoded(0x80000);
    unsigned count = file.size();
    file.read(decoded.data, count);
    for (unsigned index = 0; index < count; ++index)
        encoded.data[index] = decoded.data[count - index - 1] ^ static_cast<unsigned char>(index * 7);
    if (!decode_score_payload_406890(encoded.data, count, decoded.data, 0x80000)) {
        initialize_defaults_42ed70();
        return false;
    }
    decoded.position = 4;
    decoded.read(&flags_04, sizeof(flags_04));
    decoded.read(event_columns_08, sizeof(event_columns_08));
    decoded.read(primary_available_1c, sizeof(primary_available_1c));
    decoded.read(secondary_available_30, sizeof(secondary_available_30));
    music_paths_44.clear();
    decoded.read(&count, sizeof(count));
    for (unsigned index = 0; index < count; ++index) {
        unsigned key;
        decoded.read(&key, sizeof(key));
        music_paths_44.insert(key);
    }
    available_items_50.clear();
    decoded.read(&count, sizeof(count));
    for (unsigned index = 0; index < count; ++index) {
        unsigned key;
        decoded.read(&key, sizeof(key));
        available_items_50.insert(key);
    }
    common_counts_9c.clear();
    decoded.read(&count, sizeof(count));
    for (unsigned index = 0; index < count; ++index) {
        int key = static_cast<int>(decoded.read_u32());
        int value = static_cast<int>(decoded.read_u32());
        common_counts_9c.insert(std::map<int, int>::value_type(key, value));
    }
    unsigned characters = decoded.read_u32();
    for (unsigned character = 0; character < characters; ++character) {
        character_counts_a8[character].clear();
        decoded.read(&count, sizeof(count));
        unsigned index;
        for (index = 0; index < count; ++index) {
            int key = static_cast<int>(decoded.read_u32());
            int value = static_cast<int>(decoded.read_u32());
            character_counts_a8[character].insert(std::map<int, int>::value_type(key, value));
        }
        records_198[character].clear();
        decoded.read(&count, sizeof(count));
        for (index = 0; index < count; ++index) {
            ScoreDefaultRecord24 record;
            decoded.read(&record, sizeof(record));
            bool found = false;
            for (unsigned previous = 0; previous < records_198[character].size(); ++previous) {
                if (record.key_00 == records_198[character][previous].key_00 &&
                    record.key_08 == records_198[character][previous].key_08) {
                    found = true;
                    break;
                }
            }
            if (!found) records_198[character].push_back(record);
        }
    }
    refresh_story_progress_42e3f0();
    initialized_00 = 1;
    return true;
}
}

typedef char ScoreLoadFile_size[sizeof(th105::PlainFileReader) == 12 ? 1 : -1];
typedef char ScoreLoadRecord_size[sizeof(th105::ScoreDefaultRecord24) == 24 ? 1 : -1];
