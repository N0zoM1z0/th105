#include "characters/Character.hpp"
#include "SharedEventState.hpp"

// Kept in its own file: with the SharedEventState setters visible, VC8
// inlines them, unlike the linked 1.06a bodies.
namespace th105 {

char Character::set_shared_first_target(
    char enabled,
    float target)
{
    return g_shared_event_state.set_target_20_enabled_2c(enabled, target);
}

char Character::set_shared_second_target(
    char enabled,
    float target)
{
    return g_shared_event_state.set_target_24_enabled_2d(enabled, target);
}

char Character::set_shared_third_target(
    char enabled,
    float target)
{
    return g_shared_event_state.set_target_28_enabled_2e(enabled, target);
}

} // namespace th105
