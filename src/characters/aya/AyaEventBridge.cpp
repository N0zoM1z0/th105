#include "characters/FighterCommandBits.hpp"
#include <stddef.h>
#include "battle/WeatherIds.hpp"
#include "battle/BattleCamera.hpp"
#include "battle/effects/BattleEnvironment.hpp"
#include "characters/RosterFighters.hpp"
#include "characters/aya/AyaActions.hpp"

using namespace th105;

// Narrow 1.06a source view for Aya's event bridge. Only fields, access widths,
// virtual slots, and event payloads directly established by current target
// control flow are represented here.

unsigned char Aya::handle_character_event(int event_code)
{
    switch (event_code) {
    case 1:
        position_x = 100.0f;
        work_short_0 = 640;
        work_short_1 = 0;
        g_battle_camera.force_center_x(1, 640.0f);
        force_camera_center_y(1, static_cast<float>(work_short_0));
        g_battle_camera.force_scale(1, 1.0f);
        g_battle_camera.snap_to_target();
        return false;

    case 2:
        g_battle_camera.force_center_x(1, 640.0f);
        force_camera_center_y(1, static_cast<float>(work_short_0));
        g_battle_camera.force_scale(1, 1.0f);
        work_short_0 -= 5;
        if (work_short_0 <= 0) {
            ++work_short_1;
            work_short_0 = 0;
            if (work_short_1 >= 60)
                return false;
        }
        return true;

    case 3:
        g_battle_camera.force_center_x(0, 640.0f);
        g_battle_camera.force_center_y(0, 0.0f);
        g_battle_camera.force_scale(0, 1.0f);
        return false;

    case 4:
        g_battle_camera.force_center_x(1, 640.0f);
        g_battle_camera.force_center_y(1, 0.0f);
        g_battle_camera.force_scale(1, 1.0f);
        return false;

    case 5:
        position_x = 0.0f;
        position_y = 0.0f;
        zero_velocity_acceleration();
        set_action(FighterStand);
        return false;

    case 6:
        set_action(FighterStoryHighLeap);
        select_sequence(2);
        position_x = 480.0f;
        position_y = 800.0f;
        velocity_x = 0.0f;
        velocity_y = 0.0f;
        acceleration_y = 0.25f;
        return false;

    case 7:
    case 51:
        return current_action != FighterStand;

    case 8: {
        set_action(FighterStoryEvent8Action);
        float copied_words[3] = {0.0f, 0.0f, 0.0f};
        spawn_owned_object_via_manager(
            FighterObjectStoryCarrier, position_x, position_y, 1, 1,
            copied_words, 3);
        return false;
    }

    case 9:
        position_x = 100.0f;
        position_y = 2.0f;
        facing = 1;
        velocity_x = 6.0f;
        velocity_y = 15.0f;
        acceleration_y = 0.5f;
        set_action(FighterStoryEntranceLeap);
        return false;

    case 11:
        g_battle_camera.force_center_x(1, 640.0f);
        g_battle_camera.force_center_y(1, 0.0f);
        g_battle_camera.force_scale(1, 1.0f);
        g_battle_camera.snap_to_target();
        return false;

    case 50:
        position_x = 360.0f;
        position_y = 600.0f;
        set_action(FighterStoryEntrance);
        return false;

    case 52:
        set_action(AyaStoryDownburst);
        return false;

    case 53:
        return current_action != AyaStoryDownburst || sequence_index < 2;

    case 101:
        position_x = 920.0f;
        position_y = 600.0f;
        set_action(FighterStoryAltEntrance);
        return false;

    case 102:
    case 106:
    case 111:
    case 121:
        return current_action != FighterStoryIdle;

    case 103:
        announce_weather(WEATHER_WIND_AND_RAIN);
        seal_aura_active = 1;
        seal_aura_period = 0;
        seal_aura_duration = 180;
        return false;

    case 105: {
        Character *const other = attack_state.opponent;
        position_y = 960.0f;
        position_x = other->position_x +
            250 * static_cast<signed char>(other->facing);
        facing = static_cast<signed char>(-other->facing);
        set_action(FighterStoryEntranceLeap);
        return false;
    }

    case 110:
        goto enter_exit_pose;

    case 113:
        announce_weather(WEATHER_WIND_AND_RAIN);
        return false;

    case 120:
        facing = 1;
        position_x = 100.0f;
        position_y = 0.0f;
        velocity_x = 13.0f;
        velocity_y = 15.0f;
        acceleration_y = 0.5f;
    enter_exit_pose:
        set_action(FighterStoryReturnRight);
        return false;

    }
    return true;
}
