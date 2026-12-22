#include "characters/FighterCommandBits.hpp"
#include <stddef.h>
#include "battle/WeatherIds.hpp"
#include "battle/BattleCamera.hpp"
#include "battle/effects/BattleEnvironment.hpp"
#include "characters/RosterFighters.hpp"
#include "characters/yuyuko/YuyukoActions.hpp"

using namespace th105;

// Narrow 1.06a source view for Yuyuko's event bridge. Only fields, access widths,
// virtual slots, and event payloads directly established by current target
// control flow are represented here.

unsigned char Yuyuko::handle_character_event(int event_code)
{
    unsigned char result;
    switch (event_code) {
    case 1:
        position_x = 100.0f;
        work_short_0 = 640;
        work_short_1 = 0;
    case 2:
    case 11:
        g_battle_camera.force_center_x(1, 640.0f);
        g_battle_camera.force_center_y(1, 0.0f);
        g_battle_camera.force_scale(1, 1.0f);
        g_battle_camera.snap_to_target();
        result = 0;
        break;
    case 3:
        g_battle_camera.force_center_x(0, 640.0f);
        g_battle_camera.force_center_y(0, 0.0f);
        g_battle_camera.force_scale(0, 1.0f);
        result = 0;
        break;
    case 4:
        g_battle_camera.force_center_x(1, 640.0f);
        g_battle_camera.force_center_y(1, 0.0f);
        g_battle_camera.force_scale(1, 1.0f);
        result = 0;
        break;
    case 5:
        position_x = 0.0f; position_y = 0.0f;
        zero_velocity_acceleration();
        set_action(FighterStand);
        result = 0;
        break;
    case 6:
        set_action(FighterStoryHighLeap); select_sequence(2);
        position_x = 480.0f; position_y = 800.0f;
        velocity_x = 0.0f; velocity_y = 0.0f;
        acceleration_y = 0.25f;
        result = 0;
        break;
    case 7:
    case 51:
        result = current_action != FighterStand;
        break;
    case 8: {
        set_action(FighterStoryEvent8Action);
        float copied_words[3] = {0.0f,0.0f,0.0f};
        spawn_owned_object_via_manager(FighterObjectStoryCarrier,position_x,position_y,1,1,
            copied_words,3);
        result = 0;
        break;
    }
    case 9:
        set_action(FighterStoryEntranceLeap);
        position_x = 70.0f; position_y = 240.0f;
        zero_velocity_acceleration();
        velocity_x = 15.0f; velocity_y = 0.0f;
        acceleration_y = 0.5f;
        result = 0;
        break;
    case 50:
        position_x = 480.0f; position_y = 960.0f;
        acceleration_y = 0.1f;
        set_action(FighterStoryEntrance);
        result = 0;
        break;
    case 101:
        position_x = 800.0f; position_y = 960.0f;
        acceleration_y = 0.1f;
        set_action(FighterStoryAltEntrance);
        result = 0;
        break;
    case 102:
    case 106:
    case 111:
    case 121:
        result = current_action != FighterStoryIdle;
        break;
    case 103:
        announce_weather(WEATHER_SNOW);
        seal_aura_active = 1;
        seal_aura_period = 0;
        seal_aura_duration = 180;
        result = 0;
        break;
    case 105: {
        Character *const other = attack_state.opponent;
        position_y = 960.0f;
        position_x = other->position_x + 250 * static_cast<signed char>(other->facing);
        facing = static_cast<signed char>(-other->facing);
        set_action(FighterStoryEntranceLeap);
        result = 0;
        break;
    }
    case 110:
        set_action(FighterStoryReturnRight);
        result = 0;
        break;
    case 113:
        announce_weather(WEATHER_SNOW);
        result = 0;
        break;
    case 120:
        set_action(FighterStoryReturnRight);
        position_x = 100.0f;
        facing = 1;
        position_y = 0.0f;
        velocity_x = 7.0f;
        velocity_y = 15.0f;
        acceleration_y = 0.30000001f;
        result = 0;
        break;
    default:
        result = 1;
        break;
    }
    return result;
}
