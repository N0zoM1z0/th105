#include "ApplicationState.hpp"

namespace th105 {
ApplicationState::ApplicationState()
{
    active_scene = 0;
    pending_scene = 0;
    running = true;
}
} // namespace th105
