#include <stddef.h>
#include "battle/SharedEventState.hpp"
#include "battle/effects/BattleEnvironment.hpp"
#include "characters/RosterFighters.hpp"

using namespace th105;

// Narrow 1.06a source view for Sakuya's event bridge. The layout contains only
// fields and virtual slots directly established by current target control flow.

unsigned char Sakuya::handle_character_event(int event_code)
{
    switch (event_code) {
    case 1:
        work_short_0 = 640;
        position_x = 100.0f;
        work_short_1 = 0;
        g_shared_event_state.set_target_20_enabled_2c(1, 640.0f);
        g_shared_event_state.set_target_24_enabled_2d(1, 0.0f);
        g_shared_event_state.set_target_28_enabled_2e(1, 1.0f);
        g_shared_event_state.synchronize_targets();
        return 0;

    case 2:
    case 11:
        g_shared_event_state.set_target_20_enabled_2c(1, 640.0f);
        g_shared_event_state.set_target_24_enabled_2d(1, 0.0f);
        g_shared_event_state.set_target_28_enabled_2e(1, 1.0f);
        g_shared_event_state.synchronize_targets();
        return 0;

    case 3:
        g_shared_event_state.set_target_20_enabled_2c(0, 640.0f);
        g_shared_event_state.set_target_24_enabled_2d(0, 0.0f);
        g_shared_event_state.set_target_28_enabled_2e(0, 1.0f);
        return 0;

    case 4:
        g_shared_event_state.set_target_20_enabled_2c(1, 640.0f);
        g_shared_event_state.set_target_24_enabled_2d(1, 0.0f);
        g_shared_event_state.set_target_28_enabled_2e(1, 1.0f);
        return 0;

    case 5:
        position_x = 0.0f;
        position_y = 0.0f;
        zero_velocity_acceleration();
        set_action(0);
        return 0;

    case 6:
        set_action(790);
        select_sequence(2);
        position_x = 480.0f;
        position_y = 800.0f;
        velocity_x = 0.0f;
        velocity_y = 0.0f;
        acceleration_y = 0.25f;
        return 0;

    case 7:
    case 51:
        return current_action != 0;

    case 8: {
        set_action(139);
        float copied_words[3] = {0.0f, 0.0f, 0.0f};
        spawn_owned_object_via_manager(
            999, position_x, position_y, 1, 1,
            reinterpret_cast<const unsigned *>(copied_words), 3);
        return 0;
    }

    case 9:
        set_action(795);
        position_x = 70.0f;
        position_y = 240.0f;
        zero_velocity_acceleration();
        velocity_x = 15.0f;
        velocity_y = 0.0f;
        acceleration_y = 0.5f;
        return 0;

    case 50:
        set_action(797);
        position_x = 70.0f;
        position_y = 240.0f;
        zero_velocity_acceleration();
        velocity_x = 15.0f;
        velocity_y = 0.0f;
        acceleration_y = 0.5f;
        return 0;

    case 101:
        position_x = 800.0f;
        position_y = 0.0f;
        set_action(798);
        return 0;

    case 102:
    case 106:
    case 111:
    case 121:
        return current_action != 700;

    case 103:
        announce_weather(2);
        seal_aura_active = 1;
        seal_aura_period = 0;
        seal_aura_duration = 180;
        return 0;

    case 105: {
        Character *const other = attack_state.opponent;
        position_y = 960.0f;
        position_x = other->position_x +
            250 * static_cast<signed char>(other->facing);
        facing = static_cast<unsigned char>(-other->facing);
        set_action(795);
        return 0;
    }

    case 110:
        goto action_796;

    case 113:
        announce_weather(2);
        return 0;

    case 120:
        facing = 1;
    action_796:
        set_action(796);
        return 0;
    }
    return 1;
}
