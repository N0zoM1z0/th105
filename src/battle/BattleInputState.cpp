#include "BattleController.hpp"

namespace th105 {

unsigned char SynchronizedInputState::is_input_available_427680()
{
    return controls.live_count == 0;
}

} // namespace th105
