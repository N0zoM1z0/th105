#include "ApplicationState.hpp"

namespace th105 {
ApplicationState::ApplicationState()
{
    previous_scene = 0;
    pending_scene = 0;
    running = true;
}
} // namespace th105
