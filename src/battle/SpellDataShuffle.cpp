#include "battle/SpellData.hpp"
#include <deque>

template __declspec(noinline) std::deque<short>::iterator std::deque<short>::erase(std::deque<short>::iterator);

namespace th105 {
int __cdecl selector_random_roll(int modulus);
typedef std::deque<short> NativeShortDeque;

void SpellDataOwner::shuffle_selection()
{
    const unsigned count = selection_ids_34.size();
    if (count != 0) {
        NativeShortDeque &selection = selection_ids_34;
        int remaining = 100;
        do {
            NativeShortDeque::iterator it = selection.begin();
            it += static_cast<unsigned>(selector_random_roll(static_cast<int>(count)));
            const short value = *it;
            selection.erase(it);
            selection.push_front(value);
        } while (--remaining != 0);
    }
}
} // namespace th105
