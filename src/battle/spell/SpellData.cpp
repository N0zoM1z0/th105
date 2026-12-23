#include "SpellData.hpp"

namespace th105 {

short SpellDeck::draw_next_card_id()
{
    if (!draw_queue.empty()) {
        short result = draw_queue.front();
        draw_queue.pop_front();
        return result;
    }
    return -1;
}

} // namespace th105
