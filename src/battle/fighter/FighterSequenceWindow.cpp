#include "battle/info/InfoManager.hpp"
#include "battle/WeatherIds.hpp"
#include <deque>
#include "battle/spell/SpellRuntime.hpp"
#include "battle/collision/Collision.hpp"

namespace th105 {

static SpellCardBanner *player_indexed_callback_at(int player_index)
{
    return &g_info_manager->spell_banners[player_index];
}

typedef std::deque<FighterSequenceSlot> FighterSequenceDeque;
typedef char fighter_sequence_deque_size[
    sizeof(FighterSequenceDeque) == 0x14 ? 1 : -1];
typedef char fighter_sequence_iterator_size[
    sizeof(FighterSequenceDeque::iterator) == 0x0c ? 1 : -1];

void Character::dispatch_indexed_sequence_window(
    signed char relative_index,
    int outcome,
    int source_token)
{
    (void)outcome;

    if (hand_count == 0)
        return;

    FighterSequenceDeque::iterator iterator = hand.begin() + relative_index;

    int required_cards = static_cast<unsigned short>((*iterator).card_cost);
    required_cards -= weather == WEATHER_CLOUDY ? 1 : 0;

    signed char erase_count;
    if (required_cards < 1) {
        erase_count = 1;
    } else {
        erase_count = static_cast<signed char>(
            (*iterator).card_cost - (weather == WEATHER_CLOUDY ? 1 : 0));
    }

    if ((*iterator).record_id >= FighterSpellCardFirst) {
        cut_in.start();
    }

    player_indexed_callback_at(player_index)
        ->show_spell_card((*iterator).record_id, source_token);

    for (signed char erased = 0;
         erased < erase_count && iterator != hand.end();
         ++erased) {
        iterator = hand.erase(iterator);
    }

    hand_count = static_cast<signed char>(hand.size());
}

} // namespace th105
