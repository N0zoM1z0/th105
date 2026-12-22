#include "characters/CharacterEx.hpp"
#include "characters/FighterCommandBits.hpp"
#include <stddef.h>
#include "battle/WeatherIds.hpp"
#include "battle/BattleCamera.hpp"
#include "battle/effects/BattleEnvironment.hpp"
#include "characters/RosterFighters.hpp"
#include "characters/iku/IkuActions.hpp"

using namespace th105;

// Narrow 1.06a source view for Iku's event bridge. Current target access widths,
// two independent spawn temporaries, and unused-this helper ABIs define this view.

unsigned char Iku::handle_character_event(int event_code)
{
    float spawn_story_carrier_words[3];
    float story_reveal_words[3];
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
    case StoryCommandWaitAppear:
        return current_action != FighterStand;
    case StoryCommandCarriedAway:
        set_action(FighterStoryEvent8Action);
        spawn_story_carrier_words[0] = 0.0f;
        spawn_story_carrier_words[1] = 0.0f;
        spawn_story_carrier_words[2] = 0.0f;
        spawn_owned_object_via_manager(FighterObjectStoryCarrier, position_x, position_y, 1, 1,
            spawn_story_carrier_words, 3);
        return false;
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
        position_x = 70.0f;
        position_y = 160.0f;
        set_action(FighterStoryEntrance);
        return false;
    case StoryCommandSecondAppear:
        position_x = 1210.0f;
        position_y = 160.0f;
        set_action(FighterStoryAltEntrance);
        return false;
    case StoryCommandWaitSecondAppear:
    case StoryCommandWaitAppearBehind:
    case StoryCommandWaitLeave:
        return current_action != FighterStoryIdle;
    case StoryCommandStartSealWeather:
        announce_weather(WEATHER_TYPHOON);
        seal_aura_active = 1;
        seal_aura_period = 0;
        seal_aura_duration = 180;
        return false;
    case StoryCommandAppearBehindOpponent: {
        Character *const other = attack_state.opponent;
        position_y = 960.0f;
        position_x = other->position_x + 250 * static_cast<signed char>(other->facing);
        facing = static_cast<signed char>(-other->facing);
        set_action(FighterStoryEntranceLeap);
        return false;
    }
    case StoryCommandLeave:
        set_action(FighterStoryReturnRight);
        return false;
    case StoryCommandSignatureWeather:
        announce_weather(WEATHER_TYPHOON);
        return false;
    case IkuStoryCommandSpiralDescent:
        position_x = 800.0f;
        color_red = 32;
        color_green = 32;
        position_y = 640.0f;
        color_blue = 32;
        work_float_1 = 100.0f;
        work_short_0 = 0;
        set_action(IkuStorySpiralDescent);
        return false;
    case IkuStoryCommandDescentStage1:
        work_short_0 = 1;
        return false;
    case IkuStoryCommandDescentStage3:
        work_short_0 = 3;
        return false;
    case IkuStoryCommandClearWeather:
        announce_weather(WEATHER_NONE);
        return false;
    case IkuStoryCommandRevealBackdrop:
        set_action(STORY_REVEAL);
        story_reveal_words[0] = 0.0f;
        story_reveal_words[1] = 0.0f;
        story_reveal_words[2] = 0.0f;
        story_reveal_tint = 32;
        spawn_owned_object_via_manager(STORY_REVEAL_SCREEN_EFFECT, 0.0f, 0.0f, 1, 1,
            story_reveal_words, 3);
        return false;
    case IkuStoryCommandRestoreBackdrop:
        set_action(STORY_REVEAL);
        select_sequence(REVEAL_RESTORE_BACKDROP);
        return false;
    case IkuStoryCommandPatrolFromLeft:
        position_x = 0.0f;
        set_action(FighterStand);
        work_float_0 = 0.0f;
        work_float_1 = 100.0f;
        work_float_2 = 800.0f;
        work_float_3 = 0.0f;
        work_short_3 = 0;
        work_short_2 = 0;
        work_short_1 = 0;
        work_short_0 = 0;
        work_short_4 = 700;
        unused_cpu_word = 255;
        announce_weather(WEATHER_TYPHOON);
        story_backdrop_y = 300.0f;
        set_background_offset(0.0f, 300.0f);
        return false;
    case IkuStoryCommandPatrolFromRight:
        position_x = 1280.0f;
        set_action(FighterStoryIdle);
        work_float_0 = 0.0f;
        work_float_1 = 100.0f;
        work_float_2 = 800.0f;
        work_short_3 = 0;
        work_short_2 = 0;
        work_short_1 = 0;
        work_short_0 = 0;
        work_short_4 = 700;
        unused_cpu_word = 255;
        announce_weather(WEATHER_TYPHOON);
        story_backdrop_y = 300.0f;
        set_background_offset(0.0f, 300.0f);
        return false;
    }
    return true;
}

namespace th105 {
}
