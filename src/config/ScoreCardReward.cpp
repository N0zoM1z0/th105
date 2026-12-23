#include "ScoreData.hpp"
#include "ui/profile/ProfileDeckResourceLifetime.hpp"
#include <deque>
#include <string>
#include "battle/collision/OutcomeRandom.hpp"

namespace th105 {

namespace {

enum { COMMON_REWARD_POOL = 15 };

enum CardRewardTier {
    REWARD_TIER_FREQUENT = 0,
    REWARD_TIER_UNCOMMON = 1,
    REWARD_TIER_RARE = 2
};

} // namespace

bool ScoreData::grant_card_reward(int character_key, std::string *name_out)
{
    unsigned roll = selector_random_roll(10);
    int reward_pool;
    if (roll == 0)
        reward_pool = COMMON_REWARD_POOL;
    else if (roll < 5)
        reward_pool = reward_character_ids[selector_random_roll(reward_character_ids.size())];
    else
        reward_pool = character_key;
    roll = selector_random_roll(10);
    signed char tier;
    if (roll == 0)
        tier = REWARD_TIER_RARE;
    else
        tier = roll < 4 ? REWARD_TIER_UNCOMMON : REWARD_TIER_FREQUENT;

    std::deque<int> eligible_cards;
    SpellCardResources resources;
    SpellRecordMap::iterator it;
    std::map<int, int>::iterator owned;
    if (reward_pool == COMMON_REWARD_POOL) {
        SpellRecordMap &common = g_common_spell_tree;
        for (it = common.begin(); it != common.end(); ++it)
            if (it->second.reward_tier == tier)
                eligible_cards.push_back(it->first);
        if (eligible_cards.empty())
            return false;
        unsigned card_id = eligible_cards[selector_random_roll(eligible_cards.size())];
        *name_out = resources.find_local_then_common_spell_record(card_id)->name;
        owned = common_counts.find(card_id);
        if (owned == common_counts.end())
            common_counts.insert(std::pair<int, int>(card_id, 0));
        if (common_counts.find(card_id)->second++ == 0)
            name_out->append("<color FF8080> new</color>", 26);
    } else {
        resources.load_character_card_resources(reward_pool, 0, 0);
        for (it = resources.local_records.begin(); it != resources.local_records.end(); ++it)
            if (it->second.reward_tier == tier)
                eligible_cards.push_back(it->first);
        if (eligible_cards.empty())
            return false;
        unsigned card_id = eligible_cards[selector_random_roll(eligible_cards.size())];
        *name_out = resources.find_local_then_common_spell_record(card_id)->name;
        owned = character_counts[reward_pool].find(card_id);
        if (owned == character_counts[reward_pool].end())
            character_counts[reward_pool].insert(std::pair<int, int>(card_id, 0));
        if (character_counts[reward_pool].find(card_id)->second++ == 0)
            name_out->append("<color FF8080> new</color>", 26);
        resources.clear_spell_entries();
    }
    return true;
}
} // namespace th105
