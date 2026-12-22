#include "characters/CharacterEx.hpp"
#include "characters/FighterCommandBits.hpp"
#include <stddef.h>
#include "battle/WeatherIds.hpp"
#include "battle/BattleCamera.hpp"
#include "battle/effects/BattleEnvironment.hpp"
#include "characters/RosterFighters.hpp"
#include "characters/tenshi/TenshiActions.hpp"

using namespace th105;

// Narrow 1.06a source view for Tenshi's event bridge. Current target event
// payloads and unused-this member-call liveness define the recovered ABI.

unsigned char Tenshi::handle_character_event(int event_code)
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
    case StoryCommandWaitAppear:
        return current_action != FighterStand;
    case StoryCommandCarriedAway: {
        set_action(FighterStoryEvent8Action);
        float copied_words[3] = {0.0f, 0.0f, 0.0f};
        spawn_owned_object_via_manager(FighterObjectStoryCarrier, position_x, position_y, 1, 1,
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
        position_y = 960.0f;
        set_action(FighterStoryEntrance);
        return false;
    case StoryCommandSecondAppear:
        position_x = 800.0f;
        position_y = 960.0f;
        set_action(FighterStoryAltEntrance);
        return false;
    case StoryCommandWaitSecondAppear:
    case StoryCommandWaitAppearBehind:
    case StoryCommandWaitLeave:
    case TenshiStoryCommandWaitQuakeStrike:
    case TenshiStoryCommandWaitHeldQuakeStrike:
        return current_action != FighterStoryIdle;
    case StoryCommandStartSealWeather:
        announce_weather(WEATHER_RANDOM);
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
        announce_weather(WEATHER_RANDOM);
        return false;
    case TenshiStoryCommandLowCameraStart:
        work_short_0 = 180;
        work_short_1 = 0;
        g_battle_camera.force_center_x(1, 640.0f);
        force_camera_center_y(1, static_cast<float>(work_short_0));
        g_battle_camera.force_scale(1, 1.0f);
        g_battle_camera.snap_to_target();
        return false;
    case TenshiStoryCommandWaitLowCamera:
        g_battle_camera.force_center_x(1, 640.0f);
        force_camera_center_y(1, static_cast<float>(work_short_0));
        g_battle_camera.snap_to_target();
        return --work_short_0 > 0;
    case TenshiStoryCommandCameraRise:
        set_action(TenshiStoryCameraRise);
        return false;
    case TenshiStoryCommandQuake:
        publish_battle_layout_scalar(6.0f);
        return false;
    case TenshiStoryCommandCrashLanding:
        set_action(TenshiStoryCrashLanding);
        position_x = 800.0f;
        position_y = 100.0f;
        g_battle_camera.force_center_x(1, 640.0f);
        g_battle_camera.force_center_y(1, 0.0f);
        publish_battle_layout_scalar(25.0f);
        return false;
    case TenshiStoryCommandQuakeStrike:
        set_action(TenshiStoryQuakeStrike);
        return false;
    case TenshiStoryCommandHeldQuakeStrike:
        set_action(TenshiStoryHeldQuakeStrike);
        return false;
    case TenshiStoryCommandResumeEffect:
        story_effect_resume_requested = 1;
        return false;
    }
    return true;
}

namespace th105 {
}
