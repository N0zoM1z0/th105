#include "characters/FighterCommandBits.hpp"
#include "characters/ObjectScriptMacros.hpp"
#include "characters/tomori/Tomori.hpp"
#include "characters/tomori/TomoriObject.hpp"

using namespace th105;

void TomoriObject::finalize_action()
{
    Tomori *const tomori = owner_character;
    velocity_x = 0.0f;
    velocity_y = 0.0f;
    acceleration_x = 0.0f;
    acceleration_y = 0.0f;
    work_short_0 = 0;
    work_short_1 = 0;
    work_short_2 = 0;
    work_short_3 = 0;
    work_short_4 = 0;
    work_float_0 = 0.0f;
    work_float_1 = 0.0f;
    work_float_2 = 0.0f;
    work_float_3 = 0.0f;
    work_float_4 = 0.0f;
    graze_count = 0;
    clash_count = 0;
    if (current_action == TomoriObjectShadow || current_action == TomoriObjectYesterday) {
        TomoriEcho const fresh = {tomori->serial, position_x};
        echo() = fresh;
    }
    attack_state.collision_result = 0;
    attack_state.remaining_hits = 0;
    attack_state.skill_index = NoSkillIndex;

    switch (current_action) {
    case TomoriObjectButterfly:
    case TomoriObjectFlower: // the shadow's are dark
        if (spawn_params[3] != 0.0f)
            select_sequence(1);
        attack_state.remaining_hits = current_action == TomoriObjectFlower ? 3 : 1;
        set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
        rotation_z = spawn_params[SpawnParamHeading];
        return;

    case TomoriObjectLamp:
    case TomoriObjectOpponentShadow:
    case TomoriObjectShadow:
        ignores_time_stop = 1;
        color_alpha = 0;
        return;

    case TomoriObjectGlow:
        ignores_time_stop = 1;
        return;

    case TomoriObjectFox:
        select_sequence(static_cast<short>(spawn_params[SpawnParamVariant]));
        attack_state.remaining_hits = 1;
        attack_state.skill_index = TomoriLevelFox;
        velocity_x = spawn_params[SpawnParamSpeed];
        SET_SCALE(0.2f);
        return;

    case TomoriObjectBird:
        select_sequence(static_cast<short>(spawn_params[SpawnParamVariant]));
        attack_state.remaining_hits = sequence_index ? 5 : 3;
        attack_state.skill_index = TomoriLevelBird;
        set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
        SET_SCALE(0.2f);
        return;

    case TomoriObjectNeedle:
        attack_state.remaining_hits = 1;
        attack_state.skill_index = TomoriLevelLamp;
        set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
        rotation_z = spawn_params[SpawnParamHeading];
        return;

    case TomoriObjectBurst:
        select_sequence(static_cast<short>(spawn_params[SpawnParamVariant]));
        attack_state.skill_index = TomoriLevelSwap;
        if (sequence_index == 1) {
            flag_1 = 1;
            attack_state.remaining_hits = 1;
            burst_into_scraps(14, 9.0f);
            shake_camera(4.0f);
        } else {
            burst_into_scraps(5, 5.0f);
        }
        return;

    case TomoriObjectDarkness:
        ignores_time_stop = 1;
        select_sequence(static_cast<short>(spawn_params[SpawnParamVariant]));
        color_alpha = 0;
        return;

    case TomoriObjectScrap:
        select_sequence(static_cast<short>(spawn_params[SpawnParamVariant]));
        set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
        rotation_z = RANDOM_FLOAT(360);
        work_float_0 = RANDOM_FLOAT(20) - 10.0f;
        SCALE_RANDOMLY(60, 0.01f, 0.7f);
        return;

    case TomoriObjectRider:
        attack_state.remaining_hits = 1;
        angle_0 = spawn_params[SpawnParamHeading];
        radius_2 = 30.0f;
        color_alpha = 0;
        update_rider();
        return;

    case TomoriObjectYoukai:
        select_sequence(static_cast<short>(spawn_params[SpawnParamVariant]));
        attack_state.remaining_hits = sequence_index == 5 ? 7 : 3;
        velocity_x = spawn_params[SpawnParamSpeed];
        delay_2 = static_cast<short>(spawn_params[SpawnParamHeading]);
        color_alpha = 0;
        return;

    case TomoriObjectYesterday:
        ignores_time_stop = 1;
        count_1 = tomori->serial < Tomori::YesterdayFrames ? tomori->serial
                                                           : Tomori::YesterdayFrames;
        echo().echo_serial = tomori->serial - count_1;
        face_opponent();
        color_alpha = 0;
        return;

    case TomoriObjectCurtain:
        ignores_time_stop = 1;
        screen_space = 1;
        select_sequence(static_cast<short>(spawn_params[SpawnParamVariant]));
        position_x = sequence_index ? 650.0f : -10.0f;
        return;

    case TomoriObjectCurtainFall:
        attack_state.remaining_hits = 1;
        return;

    case FighterObjectParticle:
        start_common_particle();
        return;
    }
}
