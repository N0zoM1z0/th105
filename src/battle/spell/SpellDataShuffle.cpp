#include "battle/spell/SpellData.hpp"
#include <deque>

template __declspec(noinline) std::deque<short>::iterator std::deque<short>::erase(std::deque<short>::iterator);

namespace th105 {
int __cdecl selector_random_roll(int modulus);
typedef std::deque<short> NativeShortDeque;

void SpellDeck::shuffle_draw_queue()
{
    const unsigned count = draw_queue.size();
    if (count != 0) {
        NativeShortDeque &draws = draw_queue;
        // Move one chosen position to the front on each of the 100 passes.
        int remaining = 100;
        do {
            NativeShortDeque::iterator it = draws.begin();
            it += static_cast<unsigned>(selector_random_roll(static_cast<int>(count)));
            const short card_id = *it;
            draws.erase(it);
            draws.push_front(card_id);
        } while (--remaining != 0);
    }
}
} // namespace th105
