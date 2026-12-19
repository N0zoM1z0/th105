#include "ScoreData.hpp"
#include "ui/profile/ProfileDeckResourceLifetime.hpp"
#include <deque>
#include <string>

namespace th105 {
int __cdecl selector_random_roll(int limit);

bool ScoreData::select_story_display_name(int character_key, std::string *output)
{
    unsigned roll = selector_random_roll(10);
    int selected;
    if (roll == 0)
        selected = 15;
    else if (roll < 5)
        selected = secondary_indices[selector_random_roll(secondary_indices.size())];
    else
        selected = character_key;
    roll = selector_random_roll(10);
    signed char category;
    if (roll == 0)
        category = 2;
    else
        category = roll < 4;
    std::deque<int> choices;
    ProfileDeckResourceGroupNative20 resources;
    typedef std::map<int, SpellCardRecord> SpellMap;
    SpellMap::iterator it;
    std::map<int, int>::iterator count;
    if (selected == 15) {
        SpellMap &common = g_common_spell_tree;
        for (it = common.begin(); it != common.end(); ++it)
            if (it->second.value_3e == category)
                choices.push_back(it->first);
        if (choices.empty())
            return false;
        unsigned key = choices[selector_random_roll(choices.size())];
        *output = resources.find_local_then_common_spell_record(key)->name_00;
        count = common_counts.find(key);
        if (count == common_counts.end())
            common_counts.insert(std::pair<int, int>(key, 0));
        if (common_counts.find(key)->second++ == 0)
            output->append("<color FF8080> new</color>", 26);
    } else {
        resources.load_spell_csv_via_32e20(selected, 0, 0);
        for (it = resources.tree.begin(); it != resources.tree.end(); ++it)
            if (it->second.value_3e == category)
                choices.push_back(it->first);
        if (choices.empty())
            return false;
        unsigned key = choices[selector_random_roll(choices.size())];
        *output = resources.find_local_then_common_spell_record(key)->name_00;
        count = character_counts[selected].find(key);
        if (count == character_counts[selected].end())
            character_counts[selected].insert(std::pair<int, int>(key, 0));
        if (character_counts[selected].find(key)->second++ == 0)
            output->append("<color FF8080> new</color>", 26);
        resources.clear_spell_entries();
    }
    return true;
}
} // namespace th105
