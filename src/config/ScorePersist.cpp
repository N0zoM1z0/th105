#include "ScoreData.hpp"
#include "ScoreBuffer.hpp"
#include "assets/FileReader.hpp"

namespace th105 {
int __cdecl get_current_replay_header_code();
unsigned __cdecl encode_score_payload(const unsigned char *, unsigned, unsigned char *, unsigned);
void ScoreData::persist_42d3f0()
{
    if (!initialized)
        return;
    CFileWriter file("score.dat");
    ScoreBuffer serialized(0x80000);
    serialized.write_u32(get_current_replay_header_code());
    serialized.write(&story_progress_flags, sizeof(story_progress_flags));
    serialized.write(story_clear_difficulty_bits, sizeof(story_clear_difficulty_bits));
    serialized.write(story_route_available, sizeof(story_route_available));
    serialized.write(arcade_reward_available, sizeof(arcade_reward_available));
    serialized.write_u32(music_paths.size());
    for (std::set<unsigned>::iterator it = music_paths.begin(); it != music_paths.end(); ++it)
        serialized.write_u32(*it);
    serialized.write_u32(available_items.size());
    for (std::set<unsigned>::iterator it = available_items.begin(); it != available_items.end(); ++it)
        serialized.write_u32(*it);
    serialized.write_u32(common_counts.size());
    for (std::map<int, int>::iterator it = common_counts.begin(); it != common_counts.end(); ++it) {
        serialized.write_u32(it->first);
        serialized.write_u32(it->second);
    }
    int characters = 15;
    serialized.write(&characters, sizeof(characters));
    for (int character = 0; character < characters; ++character) {
        serialized.write_u32(character_counts[character].size());
        for (std::map<int, int>::iterator it = character_counts[character].begin();
             it != character_counts[character].end(); ++it) {
            serialized.write_u32(it->first);
            serialized.write_u32(it->second);
        }
        serialized.write_u32(story_card_results[character].size());
        for (std::vector<StoryCardResultRecord>::iterator it = story_card_results[character].begin();
             it != story_card_results[character].end(); ++it)
            serialized.write(&*it, sizeof(*it));
    }
    ScoreBuffer encoded(0x80000);
    unsigned count = encode_score_payload(serialized.data, serialized.position, encoded.data, 0x80000);
    for (unsigned index = 0; index < count; ++index)
        serialized.data[count - index - 1] = encoded.data[index] ^ static_cast<unsigned char>(index * 7);
    file.write(serialized.data, count);
}
}

typedef char ScoreSaveWriter_size[sizeof(th105::CFileWriter) == 12 ? 1 : -1];
