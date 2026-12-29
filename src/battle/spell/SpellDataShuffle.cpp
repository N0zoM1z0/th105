#include "battle/spell/SpellData.hpp"
#include <deque>
#include "battle/collision/OutcomeRandom.hpp"

template __declspec(noinline) std::deque<short>::iterator
    std::deque<short>::erase(std::deque<short>::iterator);

namespace th105 {
typedef std::deque<short> CardQueue;

void SpellDeck::shuffle_draw_queue()
{
    const unsigned count = draw_queue.size();
    if (count != 0) {
        CardQueue &draws = draw_queue;
        // Move one chosen position to the front on each of the 100 passes.
        int remaining = 100;
        do {
            CardQueue::iterator it = draws.begin();
            it += selector_random_roll(count);
            const short card_id = *it;
            draws.erase(it);
            draws.push_front(card_id);
        } while (--remaining != 0);
    }
}
} // namespace th105
