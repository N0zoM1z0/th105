#include "battle/info/InfoManager.hpp"
#include "battle/WeatherIds.hpp"
#include <deque>
#include "battle/spell/Spell.hpp"
#include "battle/collision/Collision.hpp"

namespace th105 {

static SpellCardBanner *spell_banner(int player_index)
{
    return &g_info_manager->spell_banners[player_index];
}

typedef std::deque<HandCard> HandCardDeque;
typedef char fighter_sequence_deque_size[sizeof(HandCardDeque) == 0x14 ? 1 : -1];
typedef char fighter_sequence_iterator_size[sizeof(HandCardDeque::iterator) == 0x0c ? 1 : -1];

void Character::use_hand_card(signed char relative_index, int unused_outcome,
                              int banner_hold_frames)
{
    (void)unused_outcome;

    if (hand_count == 0)
        return;

    HandCardDeque::iterator iterator = hand.begin() + relative_index;

    int required_cards = (*iterator).card_cost;
    required_cards -= weather == WEATHER_CLOUDY ? 1 : 0;

    signed char erase_count;
    if (required_cards < 1) {
        erase_count = 1;
    } else {
        erase_count = (*iterator).card_cost - (weather == WEATHER_CLOUDY ? 1 : 0);
    }

    if ((*iterator).record_id >= FighterSpellCardFirst) {
        cut_in.start();
    }

    spell_banner(player_index)->show_spell_card((*iterator).record_id, banner_hold_frames);

    for (signed char erased = 0; erased < erase_count && iterator != hand.end(); ++erased) {
        iterator = hand.erase(iterator);
    }

    hand_count = hand.size();
}

} // namespace th105
