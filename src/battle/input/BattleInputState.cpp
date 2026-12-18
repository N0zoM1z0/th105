#include "battle/BattleController.hpp"

namespace th105 {

unsigned char SynchronizedInputState::is_input_available()
{
    return controls.live_count == 0;
}

} // namespace th105
