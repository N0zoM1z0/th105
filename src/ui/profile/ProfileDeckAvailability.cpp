#include "ProfileDeckEdit.hpp"
#include "config/ScoreData.hpp"
#include <map>
#include <algorithm>
namespace th105 {
typedef std::map<int, SpellCardRecord> SpellMap;
typedef std::deque<SpellRecordMap::iterator> SpellIteratorDeque;
typedef std::map<int, int> ScoreCountMap;
int CProfileDeckEdit::available_count_for_index(int index)
{
    SpellRecordMap::iterator &spell =
        filtered_cards[index];
    ScoreCountMap::iterator found;
    found = get_score_data()
                ->character_counts[character_id].find(spell->first);
    if (found != get_score_data()
                     ->character_counts[character_id].end()) {
        return found->second < 99 ? found->second : 99;
    }
    SpellRecordMap::iterator &fallback_spell =
        filtered_cards[index];
    ScoreCountMap::iterator fallback;
    fallback = get_score_data()
                   ->common_counts.find(fallback_spell->first);
    if (fallback != get_score_data()
                        ->common_counts.end())
        return fallback->second < 99 ? fallback->second : 99;
    return 0;
}
}
