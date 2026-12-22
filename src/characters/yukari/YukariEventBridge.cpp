#include "characters/FighterCommandBits.hpp"
#include <stddef.h>
#include "battle/WeatherIds.hpp"
#include "battle/BattleCamera.hpp"
#include "battle/effects/BattleEnvironment.hpp"
#include "characters/RosterFighters.hpp"
#include "characters/yukari/YukariActions.hpp"

using namespace th105;

unsigned char Yukari::handle_character_event(int event_code)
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
            RECOVERY_EFFECT, position_x, position_y, 1, 1,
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
        set_action(FighterStoryEntrance);
        return false;
    case 11:
        g_battle_camera.force_center_x(1, 640.0f);
        g_battle_camera.force_center_y(1, 0.0f);
        g_battle_camera.force_scale(1, 1.0f);
        g_battle_camera.snap_to_target();
        return false;
    case 50:
        position_x = 240.0f;
        position_y = 0.0f;
        facing = 1;
        set_action(FighterStoryEntrance);
        return false;
    case 101:
        position_x = 960.0f;
        position_y = 0.0f;
        facing = -1;
        set_action(FighterStoryAltEntrance);
        return false;
    case 102:
    case 106:
    case 111:
    case 121:
        return current_action != FighterStoryIdle;
    case 103:
        announce_weather(WEATHER_SUNSHOWER);
        seal_aura_active = 1;
        seal_aura_period = 0;
        seal_aura_duration = 180;
        return false;
    case 104:
        announce_weather(WEATHER_SUNNY);
        return false;
    case 105: {
        Character *const other = attack_state.opponent;
        position_y = 960.0f;
        position_x = other->position_x + 250 * static_cast<signed char>(other->facing);
        facing = static_cast<signed char>(-other->facing);
        set_action(FighterStoryEntranceLeap);
        return false;
    }
    case 110:
        set_action(FighterStoryReturnRight);
        return false;
    case 113:
        announce_weather(WEATHER_SUNSHOWER);
        return false;
    case 120:
        set_action(FighterStoryReturnRight);
        position_x = 100.0f;
        facing = 1;
        position_y = 0.0f;
        velocity_x = 7.0f;
        velocity_y = 15.0f;
        acceleration_y = 0.30000001f;
        return false;
    case 155:
        set_action(YukariStoryEventVolley);
        return false;
    case 156:
        if (current_action == YukariStoryEventVolley && sequence_index == 1)
            return false;
        if (current_action != YukariStoryEventVolley)
            return false;
        break;
    }
    return true;
}
