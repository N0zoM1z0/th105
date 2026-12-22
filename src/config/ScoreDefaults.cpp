#include "ui/profile/PlayerSlotRecord.hpp"
#include "ui/profile/ProfileDeckResourceLifetime.hpp"
#include "battle/spell/SpellData.hpp"
#include "assets/CsvContext.hpp"
#include <map>
#include <set>
#include <vector>
#include <cstring>
#include <stddef.h>
#include "ScoreData.hpp"
#include "characters/CharacterIds.hpp"
#include "characters/FighterCommandBits.hpp"
#include "battle/spell/SpellRuntime.hpp"
namespace th105 {
const char *__cdecl character_key_to_name(int);
int __cdecl resolve_scenario_event_name(std::string);
void ScoreData::initialize_defaults()
{
    PlayerSlotRecord defaults;
    defaults.initialize_defaults();
    std::memset(story_clear_difficulty_bits, 0, sizeof(story_clear_difficulty_bits));
    std::memset(story_route_available, 0, sizeof(story_route_available));
    std::memset(arcade_reward_available, 0, sizeof(arcade_reward_available));
    available_items.clear();
    music_paths.clear();
    unused_route_ids.erase(unused_route_ids.begin(), unused_route_ids.end());
    unused_reward_ids.erase(unused_reward_ids.begin(), unused_reward_ids.end());
    SpellCardResources resources;
    typedef std::map<int, SpellCardRecord> SpellMap;
    SpellMap &common = g_common_spell_tree;
    for (SpellMap::iterator it = common.begin(); it != common.end(); ++it)
        common_counts.insert(std::pair<int, int>(it->first, 0));
    for (int character = 0; character < CharacterCount; ++character) {
        character_counts[character].clear();
        resources.load_character_card_resources(character, 0, 0);
        for (SpellMap::iterator it = resources.local_records.begin(); it != resources.local_records.end(); ++it)
            character_counts[character].insert(std::pair<int, int>(it->first, 0));
        resources.clear_spell_entries();
        std::deque<short> deck;
        defaults.load_default_deck(&deck, character);
        for (unsigned index = 0; index < deck.size(); ++index) {
            std::map<int, int>::iterator count = character_counts[character].find(deck[index]);
            if (count != character_counts[character].end()) {
                ++count->second;
            } else {
                count = common_counts.find(deck[index]);
                if (count != common_counts.end())
                    count->second = count->second > 4 ? count->second : 4;
            }
        }
        story_card_results[character].clear();
        StoryCardResultRecord record;
        CsvContext reader;
        std::string path("data/csv/");
        path.append(character_key_to_name(character));
        path.append("/story.csv", 10);
        reader.load(path.c_str());
        int groups = reader.next_int();
        reader.advance_row();
        for (int group = 0; group < groups; ++group) {
            reader.next_int();
            std::string name;
            reader.next_string(name);
            record.opponent_character = resolve_scenario_event_name(name);
            int rows = reader.next_int();
            reader.advance_row();
            for (int row = 0; row < rows; ++row) {
                for (int difficulty = 0; difficulty < DifficultyLunatic + 1; ++difficulty) {
                    record.record_id = reader.next_int();
                    record.difficulty = difficulty;
                    if (record.record_id < FighterSpellCardFirst) {
                        bool found = false;
                        unsigned index = 0;
                        for (; index < story_card_results[character].size(); ++index) {
                            if (record.opponent_character == story_card_results[character][index].opponent_character &&
                                record.record_id == story_card_results[character][index].record_id)
                            {
                                found = true;
                                break;
                            }
                        }
                        if (!found)
                            story_card_results[character].push_back(record);
                    }
                }
                reader.advance_row();
            }
        }
    }
    story_route_available[0] = 1;
    story_route_available[1] = 1;
    story_route_available[2] = 1;
    std::memset(arcade_reward_available, 1, 13);
    available_items.insert(10);
    available_items.insert(11);
    story_progress_flags = 0;
    refresh_story_progress();
    initialized = 1;
}
typedef char ScoreDefaults_resources_size[sizeof(SpellCardResources) == 0x20 ? 1 : -1];
typedef char ScoreDefaults_record_size[sizeof(StoryCardResultRecord) == 0x18 ? 1 : -1];
}
