#include "battle/BattleController.hpp"

extern template short &std::deque<short>::front();

namespace th105 {

typedef char SynchronizedInputState_queue_offset[
    offsetof(SynchronizedInputState, controls) == 0x3c ? 1 : -1];

unsigned short BattleInputGate::peek_front_control_word(
    unsigned short *output)
{
    lock_124.enter();

    SynchronizedInputState *state = input_104;
    if (state->controls.live_count) {
        std::deque<short> &queue =
            reinterpret_cast<std::deque<short> &>(state->controls);
        *output = static_cast<unsigned short>(queue.front());
    } else {
        *output = 0;
    }

    const unsigned short value = *output;
    lock_124.leave();
    return value;
}

} // namespace th105
