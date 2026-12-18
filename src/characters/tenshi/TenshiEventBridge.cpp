#include <stddef.h>
#include "battle/SharedEventState.hpp"
#include "battle/effects/BattleEnvironment.hpp"
#include "characters/RosterFighters.hpp"

using namespace th105;

// Narrow 1.06a source view for Tenshi's event bridge. Current target event
// payloads and unused-this member-call liveness define the recovered ABI.

unsigned char Tenshi::handle_character_event(int event_code)
{
    switch (event_code) {
    case 1:
        position_x = 100.0f;
        work_short_0 = 640;
        work_short_1 = 0;
        g_shared_event_state.set_target_20_enabled_2c(1, 640.0f);
        set_shared_second_target(1, static_cast<float>(work_short_0));
        g_shared_event_state.set_target_28_enabled_2e(1, 1.0f);
        g_shared_event_state.synchronize_targets();
        return false;
    case 2:
        g_shared_event_state.set_target_20_enabled_2c(1, 640.0f);
        set_shared_second_target(1, static_cast<float>(work_short_0));
        g_shared_event_state.set_target_28_enabled_2e(1, 1.0f);
        work_short_0 -= 5;
        if (work_short_0 <= 0) {
            ++work_short_1;
            work_short_0 = 0;
            if (work_short_1 >= 60)
                return false;
        }
        return true;
    case 3:
        g_shared_event_state.set_target_20_enabled_2c(0, 640.0f);
        g_shared_event_state.set_target_24_enabled_2d(0, 0.0f);
        g_shared_event_state.set_target_28_enabled_2e(0, 1.0f);
        return false;
    case 4:
        g_shared_event_state.set_target_20_enabled_2c(1, 640.0f);
        g_shared_event_state.set_target_24_enabled_2d(1, 0.0f);
        g_shared_event_state.set_target_28_enabled_2e(1, 1.0f);
        return false;
    case 5:
        position_x = 0.0f;
        position_y = 0.0f;
        zero_velocity_acceleration();
        set_action(0);
        return false;
    case 6:
        set_action(790);
        select_sequence(2);
        position_x = 480.0f;
        position_y = 800.0f;
        velocity_x = 0.0f;
        velocity_y = 0.0f;
        acceleration_y = 0.25f;
        return false;
    case 7:
    case 51:
        return current_action != 0;
    case 8: {
        set_action(139);
        float copied_words[3] = {0.0f, 0.0f, 0.0f};
        spawn_owned_object_via_manager(999, position_x, position_y, 1, 1,
            reinterpret_cast<const unsigned *>(copied_words), 3);
        return false;
    }
    case 9:
        position_x = 100.0f;
        position_y = 2.0f;
        facing = 1;
        velocity_x = 6.0f;
        velocity_y = 15.0f;
        acceleration_y = 0.5f;
        set_action(797);
        return false;
    case 11:
        g_shared_event_state.set_target_20_enabled_2c(1, 640.0f);
        g_shared_event_state.set_target_24_enabled_2d(1, 0.0f);
        g_shared_event_state.set_target_28_enabled_2e(1, 1.0f);
        g_shared_event_state.synchronize_targets();
        return false;
    case 50:
        position_x = 480.0f;
        position_y = 960.0f;
        set_action(797);
        return false;
    case 101:
        position_x = 800.0f;
        position_y = 960.0f;
        set_action(798);
        return false;
    case 102:
    case 106:
    case 111:
    case 136:
    case 138:
        return current_action != 700;
    case 103:
        announce_weather(14);
        seal_aura_active = 1;
        seal_aura_period = 0;
        seal_aura_duration = 180;
        return false;
    case 105: {
        Character *const other = attack_state.opponent;
        position_y = 960.0f;
        position_x = other->position_x + 250 * static_cast<signed char>(other->facing);
        facing = static_cast<signed char>(-other->facing);
        set_action(795);
        return false;
    }
    case 110:
        set_action(796);
        return false;
    case 113:
        announce_weather(14);
        return false;
    case 130:
        work_short_0 = 180;
        work_short_1 = 0;
        g_shared_event_state.set_target_20_enabled_2c(1, 640.0f);
        set_shared_second_target(1, static_cast<float>(work_short_0));
        g_shared_event_state.set_target_28_enabled_2e(1, 1.0f);
        g_shared_event_state.synchronize_targets();
        return false;
    case 131:
        g_shared_event_state.set_target_20_enabled_2c(1, 640.0f);
        set_shared_second_target(1, static_cast<float>(work_short_0));
        g_shared_event_state.synchronize_targets();
        return --work_short_0 > 0;
    case 132:
        set_action(788);
        return false;
    case 133:
        publish_battle_layout_scalar(6.0f);
        return false;
    case 134:
        set_action(780);
        position_x = 800.0f;
        position_y = 100.0f;
        g_shared_event_state.set_target_20_enabled_2c(1, 640.0f);
        g_shared_event_state.set_target_24_enabled_2d(1, 0.0f);
        publish_battle_layout_scalar(25.0f);
        return false;
    case 135:
        set_action(781);
        return false;
    case 137:
        set_action(782);
        return false;
    case 139:
        word_78e = 1;
        return false;
    }
    return true;
}

namespace th105 {
}
