#include "characters/CharacterEx.hpp"
#include "characters/FighterCommandBits.hpp"
#include <stddef.h>
#include "battle/WeatherIds.hpp"
#include "battle/BattleCamera.hpp"
#include "battle/effects/BattleEnvironment.hpp"
#include "characters/RosterFighters.hpp"
#include "characters/suika/SuikaActions.hpp"

using namespace th105;

// Narrow 1.06a source view for Suika's event bridge. Only fields, access widths,
// virtual slots, and event payloads directly established by current target
// control flow are represented here.

unsigned char Suika::handle_character_event(int event_code)
{
    switch (event_code) {
    case StoryCommandOpeningCameraStart:
        position_x = 100.0f;
        work_short_0 = 640;
        work_short_1 = 0;
        g_battle_camera.force_center_x(1, 640.0f);
        force_camera_center_y(1, static_cast<float>(work_short_0));
        g_battle_camera.force_scale(1, 1.0f);
        g_battle_camera.snap_to_target();
        return false;

    case StoryCommandOpeningCameraDescend:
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
        position_x = 100.0f;
        position_y = 2.0f;
        facing = 1;
        velocity_x = 6.0f;
        velocity_y = 15.0f;
        acceleration_y = 0.5f;
        set_action(FighterStoryEntrance);
        return false;

    case StoryCommandSnapCamera:
        g_battle_camera.force_center_x(1, 640.0f);
        g_battle_camera.force_center_y(1, 0.0f);
        g_battle_camera.force_scale(1, 1.0f);
        g_battle_camera.snap_to_target();
        return false;

    case StoryCommandAppear:
        position_x = 480.0f;
        position_y = 180.0f;
        facing = 1;
        set_action(FighterStoryEntrance);
        return false;

    case StoryCommandWaitAppear:
        return current_action != FighterStoryEntrance || sequence_index != 3;

    case StoryCommandSecondAppear:
        position_x = 800.0f;
        position_y = 180.0f;
        set_action(FighterStoryAltEntrance);
        return false;

    case StoryCommandWaitSecondAppear:
        return current_action != FighterStoryAltEntrance || sequence_index != 3;

    case StoryCommandStartSealWeather:
        announce_weather(WEATHER_SPRINKLE);
        seal_aura_active = 1;
        seal_aura_period = 0;
        seal_aura_duration = 180;
        return false;

    case StoryCommandAppearBehindOpponent: {
        Character *const other = attack_state.opponent;
        position_y = 960.0f;
        work_float_1 = other->position_x +
            250 * static_cast<signed char>(other->facing);
        facing = static_cast<signed char>(-other->facing);
        set_action(FighterStoryEntranceLeap);
        work_short_2 = 0;
        return false;
    }

    case StoryCommandWaitAppearBehind:
        return current_action != FighterStoryEntranceLeap || sequence_index != 1;

    case SuikaStoryCommandReleasePose:
        work_short_2 = 1;
        return false;

    case StoryCommandLeave:
        set_action(FighterStoryReturnRight);
        return false;

    case StoryCommandWaitLeave:
        return current_action != FighterStoryIdle;

    case StoryCommandSignatureWeather:
        announce_weather(WEATHER_SPRINKLE);
        return false;

    }
    return true;
}
