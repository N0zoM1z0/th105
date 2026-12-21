#include "ScoreData.hpp"
#include "ScoreBuffer.hpp"
#include "assets/FileReader.hpp"

namespace th105 {
unsigned __cdecl decode_score_payload(const unsigned char *, unsigned, unsigned char *, unsigned);
bool ScoreData::load_42f6f0()
{
    CFileReader file("score.dat");
    if (!file.is_open()) {
        initialize_defaults_42ed70();
        return false;
    }
    ScoreBuffer decoded(0x80000);
    ScoreBuffer encoded(0x80000);
    unsigned count = file.size();
    file.read(decoded.data, count);
    for (unsigned index = 0; index < count; ++index)
        encoded.data[index] = decoded.data[count - index - 1] ^ static_cast<unsigned char>(index * 7);
    if (!decode_score_payload(encoded.data, count, decoded.data, 0x80000)) {
        initialize_defaults_42ed70();
        return false;
    }
    decoded.position = 4;
    decoded.read(&story_progress_flags, sizeof(story_progress_flags));
    decoded.read(story_clear_difficulty_bits, sizeof(story_clear_difficulty_bits));
    decoded.read(story_route_available, sizeof(story_route_available));
    decoded.read(arcade_reward_available, sizeof(arcade_reward_available));
    music_paths.clear();
    decoded.read(&count, sizeof(count));
    for (unsigned index = 0; index < count; ++index) {
        unsigned key;
        decoded.read(&key, sizeof(key));
        music_paths.insert(key);
    }
    available_items.clear();
    decoded.read(&count, sizeof(count));
    for (unsigned index = 0; index < count; ++index) {
        unsigned key;
        decoded.read(&key, sizeof(key));
        available_items.insert(key);
    }
    common_counts.clear();
    decoded.read(&count, sizeof(count));
    for (unsigned index = 0; index < count; ++index) {
        int key = static_cast<int>(decoded.read_u32());
        int value = static_cast<int>(decoded.read_u32());
        common_counts.insert(std::map<int, int>::value_type(key, value));
    }
    unsigned characters = decoded.read_u32();
    for (unsigned character = 0; character < characters; ++character) {
        character_counts[character].clear();
        decoded.read(&count, sizeof(count));
        unsigned index;
        for (index = 0; index < count; ++index) {
            int key = static_cast<int>(decoded.read_u32());
            int value = static_cast<int>(decoded.read_u32());
            character_counts[character].insert(std::map<int, int>::value_type(key, value));
        }
        story_card_results[character].clear();
        decoded.read(&count, sizeof(count));
        for (index = 0; index < count; ++index) {
            StoryCardResultRecord record;
            decoded.read(&record, sizeof(record));
            bool found = false;
            for (unsigned previous = 0; previous < story_card_results[character].size(); ++previous) {
                if (record.opponent_character == story_card_results[character][previous].opponent_character &&
                    record.record_id == story_card_results[character][previous].record_id) {
                    found = true;
                    break;
                }
            }
            if (!found) story_card_results[character].push_back(record);
        }
    }
    refresh_story_progress();
    initialized = 1;
    return true;
}
}

typedef char ScoreLoadFile_size[sizeof(th105::CFileReader) == 12 ? 1 : -1];
typedef char ScoreLoadRecord_size[sizeof(th105::StoryCardResultRecord) == 24 ? 1 : -1];
