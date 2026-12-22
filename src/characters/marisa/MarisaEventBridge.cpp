#include "characters/CharacterEx.hpp"
#include "characters/FighterCommandBits.hpp"
#include <stddef.h>
#include "battle/WeatherIds.hpp"
#include "battle/BattleCamera.hpp"
#include "battle/effects/BattleEnvironment.hpp"
#include "characters/RosterFighters.hpp"
#include "characters/marisa/MarisaActions.hpp"

using namespace th105;

// Narrow 1.06a source view for Marisa's event bridge. Only current-target
// proven Character fields and virtual slots are modeled here.

unsigned char Marisa::handle_character_event(int event_code)
{
    switch (event_code) {
    case StoryCommandOpeningCameraStart:
        work_short_0 = 640;
        position_x = 100.0f;
        work_short_1 = 0;
        // fall through
    case StoryCommandOpeningCameraDescend:
    case StoryCommandSnapCamera:
        g_battle_camera.force_center_x(1, 640.0f);
        g_battle_camera.force_center_y(1, 0.0f);
        g_battle_camera.force_scale(1, 1.0f);
        g_battle_camera.snap_to_target();
        return false;

    case StoryCommandReleaseCamera:
        g_battle_camera.force_center_x(0, 640.0f);
        g_battle_camera.force_center_y(0, 0.0f);
        g_battle_camera.force_scale(0, 1.0f);
        return false;

    case StoryCommandCenterCamera:
        g_battle_camera.force_center_x(1, 640.0f);
        g_battle_camera.force_center_y(1, 0.0f);
        g_battle_camera.force_scale(1, 1.0f);
        return false;

    case StoryCommandResetFighter:
        position_x = 0.0f;
        position_y = 0.0f;
        zero_velocity_acceleration();
        set_action(FighterStand);
        return false;

    case StoryCommandDropIn:
        set_action(FighterStoryHighLeap);
        select_sequence(2);
        position_x = 480.0f;
        position_y = 800.0f;
        velocity_x = 0.0f;
        velocity_y = 0.0f;
        acceleration_y = 0.25f;
        return false;

    case StoryCommandWaitUntilStanding:
    case StoryCommandWaitAppear:
        return current_action != FighterStand;

    case StoryCommandCarriedAway: {
        set_action(FighterStoryEvent8Action);
        float copied_words[3] = {0.0f, 0.0f, 0.0f};
        spawn_owned_object_via_manager(
            FighterObjectStoryCarrier, position_x, position_y, 1, 1,
            copied_words, 3);
        return false;
    }

    case StoryCommandLeapIn:
        set_action(FighterStoryEntranceLeap);
        position_x = 70.0f;
        position_y = 240.0f;
        zero_velocity_acceleration();
        velocity_x = 15.0f;
        velocity_y = 0.0f;
        acceleration_y = 0.5f;
        return false;

    case StoryCommandAppear:
        set_action(FighterStoryEntrance);
        position_x = 70.0f;
        position_y = 240.0f;
        zero_velocity_acceleration();
        velocity_x = 15.0f;
        velocity_y = 0.0f;
        acceleration_y = 0.5f;
        return false;

    case StoryCommandSecondAppear:
        position_x = 1218.0f;
        position_y = 240.0f;
        set_action(FighterStoryAltEntrance);
        return false;

    case StoryCommandWaitSecondAppear:
    case StoryCommandWaitAppearBehind:
    case StoryCommandWaitLeave:
    case StoryCommandWaitRunOff:
        return current_action != FighterStoryIdle;

    case StoryCommandStartSealWeather:
        announce_weather(WEATHER_DRIZZLE);
        seal_aura_active = 1;
        seal_aura_period = 0;
        seal_aura_duration = 180;
        return false;

    case StoryCommandAppearBehindOpponent: {
        Character *const other = attack_state.opponent;
        position_y = 960.0f;
        position_x = other->position_x +
            250 * static_cast<signed char>(other->facing);
        facing = static_cast<signed char>(-other->facing);
        set_action(FighterStoryEntranceLeap);
        return false;
    }

    case MarisaStoryCommandReleasePose:
        work_short_2 = 1;
        return false;

    case StoryCommandLeave:
        goto enter_exit_pose;

    case StoryCommandSignatureWeather:
        announce_weather(WEATHER_DRIZZLE);
        return false;

    case StoryCommandRunOff:
        facing = 1;
    enter_exit_pose:
        set_action(FighterStoryReturnRight);
        return false;
    }
    return true;
}
