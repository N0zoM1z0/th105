#include "audio/BgmPlayback.hpp"
#include "battle/WeatherIds.hpp"
#include <stddef.h>
#include "characters/CharacterEx.hpp"
#include "battle/BattleCamera.hpp"
#include "characters/FighterCommandBits.hpp"
#include "battle/BattleState.hpp"
#include "ui/scene/SceneTransitionState.hpp"
#include "battle/StageIds.hpp"

namespace th105 {

unsigned char CharacterEx::handle_system_command(int command)
{
    switch (command) {
    case ScenarioStandAtRightEdge:
        position_x = 1280.0f;
        set_action(FighterStoryIdle);
        return 0;
    case ScenarioReturnFromRight: {
        g_battle_camera.force_center_x(true, 640.0f);
        float value = camera_y_0;
        force_camera_center_y(true, value);
        g_battle_camera.force_scale(true, 1.0f);
        set_action(FighterStoryReturnLeft);
        return 0;
    }
    case ScenarioHighLeap:
        set_action(FighterStoryHighLeap);
        return 0;
    case ScenarioEndPose:
        story_pose_exit_requested = 1;
        return 0;
    case ScenarioClearWeather:
        announce_weather(WEATHER_NONE);
        return 0;
    case ScenarioFadeInBlack:
        start_scene_fade_in(0xff000000u, 60);
        return 0;
    case ScenarioFadeOutBlack:
        start_scene_fade_out(0xff000000u, 60);
        return 0;
    case ScenarioFadeInWhite:
        start_scene_fade_in(0xffffffffu, 60);
        return 0;
    case ScenarioFadeOutWhite:
        start_scene_fade_out(0xffffffffu, 180);
        return 0;
    case ScenarioStartSealAura:
        seal_aura_active = 1;
        seal_aura_period = 0;
        seal_aura_duration = 120;
        return 0;
    case ScenarioStopSealAura:
        seal_aura_active = 0;
        return 0;
    case ScenarioShowBhavaAgra:
        set_background_offset(0.0f, 0.0f);
        if (g_battle_stage == StageAboveTheSky) {
            change_stage(StageBhavaAgra, 0);
            play_bgm("data/bgm/st05.ogg");
        }
        return 0;
    case ScenarioShowHakureiShrine:
        set_background_offset(0.0f, 0.0f);
        if (g_battle_stage == StageAboveTheSky) {
            change_stage(StageHakureiShrine, 0);
            play_bgm("data/bgm/st05.ogg");
        }
        return 0;
    case ScenarioShowCollapsedShrine:
        set_background_offset(0.0f, 0.0f);
        if (g_battle_stage == StageAboveTheSky) {
            change_stage(StageCollapsedShrine, 0);
            play_bgm("data/bgm/st05.ogg");
        }
        return 0;
    case ScenarioWaitForDefeatPose:
        if (current_action == FighterDefeated && sequence_index == 2)
            return 0;
        return 1;
    case ScenarioShowDefeated:
        set_action(FighterDefeated);
        select_sequence(3);
        return 0;
    case ScenarioWaitForStand:
        return current_action != FighterStand;
    default:
        return handle_character_event(command);
    }
}
}
