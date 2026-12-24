// 0x005F6700: starting state of each action (velocity, hit state, timers).
#include "audio/SystemSounds.hpp"
#include "characters/FighterCommandBits.hpp"
#include "characters/RosterFighters.hpp"
#include "battle/collision/CollisionResults.hpp"
#include "characters/komachi/KomachiActions.hpp"

using namespace th105;

void Komachi::finalize_action()
{
    switch (current_action) {
    case FighterWalkForward:
        velocity_x = 6.0f;
        return;

    case FighterWalkBackward:
        velocity_x = -5.0f;
        return;

    case FighterFlight:
        reset_transform();
        velocity_x = 0;
        count_3 = 0;
        velocity_y = 0;
        acceleration_y = 0.6f;
        center_x = 0;
        center_y = 95.0f;
        speed_0 = 12.0f;
        work_float_4 = 0;
        return;

    case FighterAttackA:
    case FighterAttackFarA:
    case FighterAttack2A:
    case FighterAttackAAA:
    case FighterAttackAAAA:
        if (carry_dash_momentum == 0) {
            zero_velocity_acceleration();
        }
        attack_state.collision_result = 0;
        attack_state.remaining_hits = 1;
        return;

    case FighterAttack6A:
        if (carry_dash_momentum == 0) {
            zero_velocity_acceleration();
        }
        attack_state.collision_result = 0;
        carry_dash_momentum = 0;
        attack_state.remaining_hits = 1;
        button_held = 1;
        return;

    case FighterAttack3A:
        carry_dash_momentum = 0;
        attack_state.remaining_hits = 1;
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        button_held = 1;
        return;

    case FighterDashAttackA:
        velocity_y = 0;
        carry_dash_momentum = 0;
        attack_state.collision_result = 0;
        velocity_x = 17.5f;
        attack_state.remaining_hits = 1;
        acceleration_y = 0;
        return;

    case FighterAirAttackA:
        work_short_0 = 0;
        attack_state.collision_result = 0;
        attack_state.remaining_hits = 1;
        return;

    case FighterAirAttack6A:
    case FighterAirAttack2A:
    case FighterAirAttack8A:
        attack_state.remaining_hits = 1;
        attack_state.collision_result = 0;
        button_held = 1;
        return;

    case FighterAirDiveAttack:
        acceleration_y = 0.5f;
        attack_state.remaining_hits = 1;
        attack_state.collision_result = 0;
        return;

    case FighterAttackAA:
        carry_dash_momentum = 0;
        attack_state.collision_result = 0;
        attack_state.remaining_hits = 1;
        return;

    case FighterShotB:
    case FighterShot6B:
    case FighterShot2B:
        attack_state.collision_result = CollisionHitConfirm;
        zero_velocity_acceleration();
        work_float_0 = 0;
        work_float_1 = 0;
        work_short_0 = 0;
        work_short_1 = 0;
        work_float_2 = 0;
        work_short_2 = 0;
        button_held = 1;
        return;

    case FighterAirShotB:
    case FighterAirShot6B:
    case FighterAirShot2B:
        work_float_0 = 0;
        work_short_0 = 0;
        work_float_1 = 0;
        work_short_1 = 0;
        work_float_2 = 0;
        work_short_2 = 0;
        acceleration_y = 0;
        attack_state.collision_result = CollisionHitConfirm;
        button_held = 1;
        velocity_x *= 0.2f;
        velocity_y *= 0.2f;
        return;

    case FighterDashShotB:
        velocity_x = 17.5f;
        carry_dash_momentum = 0;
        work_short_0 = 0;
        attack_state.collision_result = 0;
        velocity_y = 0;
        attack_state.remaining_hits = 1;
        return;

    case FighterAirShot4B:
        carry_dash_momentum = 0;
        acceleration_y = 0.35f;
        work_short_0 = 0;
        attack_state.collision_result = 0;
        attack_state.remaining_hits = 1;
        return;

    case FighterShotC:
        attack_state.collision_result = CollisionHitConfirm;
        zero_velocity_acceleration();
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_3 = 0;
        work_short_4 = 0;
        button_held = 1;
        return;

    case FighterShot6C:
        attack_state.collision_result = CollisionHitConfirm;
        zero_velocity_acceleration();
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_3 = 0;
        button_held = 1;
        return;

    case REQUEST_ORB_BURSTS:
        attack_state.collision_result = CollisionHitConfirm;
        zero_velocity_acceleration();
        work_short_1 = 0;
        work_short_3 = 0;
        work_short_0 = 0;
        work_short_4 = 0;
        return;

    case FighterAirShotC:
        acceleration_y = 0;
        work_short_0 = 0;
        velocity_x *= 0.2f;
        work_short_1 = 0;
        work_short_3 = 0;
        work_short_4 = 0;
        attack_state.collision_result = CollisionHitConfirm;
        button_held = 1;
        velocity_y *= 0.2f;
        return;

    case FighterAirShot6C:
    case FighterAirShot2C:
        acceleration_y = 0;
        work_short_0 = 0;
        attack_state.collision_result = CollisionHitConfirm;
        button_held = 1;
        velocity_x *= 0.2f;
        work_short_1 = 0;
        work_short_3 = 0;
        velocity_y *= 0.2f;
        return;

    case FighterDashShotC:
        velocity_x = 17.5f;
        if (carry_dash_momentum == 0) {
            zero_velocity_acceleration();
        }
        attack_state.collision_result = 0;
        attack_state.remaining_hits = 1;
        return;

    case KomachiSkillMayowazuIkitaHitodama:
    case KomachiSkillMayowazuIkitaHitodama + SkillStrong:
        attack_state.skill_index = KomachiLevelMayowazuIkitaHitodama;
        zero_velocity_acceleration();
        attack_state.remaining_hits = 0;
        carry_dash_momentum = 0;
        attack_state.collision_result = CollisionHitConfirm;
        return;

    case KomachiSkillReaperScythe:
    case KomachiSkillReaperScythe + SkillStrong:
        attack_state.skill_index = KomachiLevelReaperScythe;
        zero_velocity_acceleration();
        attack_state.remaining_hits = 0;
        carry_dash_momentum = 0;
        attack_state.collision_result = CollisionHitConfirm;
        button_held = 1;
        return;

    case KomachiSkillReaperScythe + SkillAirborne:
    case KomachiSkillReaperScythe + SkillAirborneStrong:
        velocity_x *= 0.1f;
        attack_state.remaining_hits = 0;
        carry_dash_momentum = 0;
        attack_state.skill_index = KomachiLevelReaperScythe;
        attack_state.collision_result = CollisionHitConfirm;
        button_held = 1;
        velocity_y *= 0.1f;
        acceleration_y = 0;
        return;

    case KomachiSkillPassingHitodama:
    case KomachiSkillPassingHitodama + SkillStrong:
        attack_state.skill_index = KomachiLevelPassingHitodama;
        zero_velocity_acceleration();
        attack_state.remaining_hits = 0;
        carry_dash_momentum = 0;
        attack_state.collision_result = CollisionHitConfirm;
        return;

    case KomachiSkillJibakurei:
    case KomachiSkillJibakurei + SkillStrong:
        attack_state.skill_index = KomachiLevelJibakurei;
        zero_velocity_acceleration();
        attack_state.collision_result = CollisionHitConfirm;
        carry_dash_momentum = 0;
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_2 = 0;
        return;

    case KomachiSkillShideNoKaze:
        attack_state.skill_index = KomachiLevelShideNoKaze;
        zero_velocity_acceleration();
        attack_state.remaining_hits = 8;
        attack_state.collision_result = 0;
        carry_dash_momentum = 0;
        work_short_0 = 0;
        return;

    case KomachiSkillShideNoKaze + SkillStrong:
        attack_state.skill_index = KomachiLevelShideNoKaze;
        zero_velocity_acceleration();
        attack_state.remaining_hits = 12;
        attack_state.collision_result = 0;
        carry_dash_momentum = 0;
        work_short_0 = 0;
        return;

    case KomachiSkillDakkonNoGi:
    case KomachiSkillDakkonNoGi + SkillStrong:
    case KomachiSkillDakkonNoGi + SkillAirborne:
    case KomachiSkillDakkonNoGi + SkillAirborneStrong:
        attack_state.skill_index = KomachiLevelDakkonNoGi;
        work_short_4 = 0;
        attack_state.collision_result = CollisionHitConfirm;
        zero_velocity_acceleration();
        button_held = 0;
        return;

    case KomachiSkillMugenNoMichi:
    case KomachiSkillMugenNoMichi + SkillStrong:
        attack_state.skill_index = KomachiLevelMugenNoMichi;
        attack_state.collision_result = CollisionHitConfirm;
        zero_velocity_acceleration();
        button_held = 1;
        return;

    case KomachiSkillTrialWelcome:
        work_float_0 = 0;
        attack_state.remaining_hits = 1;
        attack_state.skill_index = KomachiLevelTrialWelcome;
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        button_held = 1;
        return;

    case KomachiSkillTrialWelcome + SkillStrong:
        attack_state.remaining_hits = 1;
        push_0 = 1;
        attack_state.skill_index = KomachiLevelTrialWelcome;
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        button_held = 1;
        return;

    case KomachiSkillLazyFuyuurei:
    case KomachiSkillLazyFuyuurei + SkillStrong:
        attack_state.skill_index = KomachiLevelLazyFuyuurei;
        attack_state.collision_result = CollisionHitConfirm;
        zero_velocity_acceleration();
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_2 = 0;
        work_short_3 = 0;
        button_held = 1;
        return;

    case KomachiSkillLonelyJibakurei:
    case KomachiSkillLonelyJibakurei + SkillStrong:
        attack_state.skill_index = KomachiLevelLonelyJibakurei;
        attack_state.collision_result = CollisionHitConfirm;
        zero_velocity_acceleration();
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_2 = 0;
        work_short_3 = 0;
        button_held = 1;
        return;

    case FighterSkillActionLast:
        attack_state.collision_result = CollisionHitConfirm;
        zero_velocity_acceleration();
        work_short_1 = 0;
        work_short_3 = 0;
        count_0 = 0;
        work_short_4 = 0;
        return;

    case KomachiSpellRiverFlow:
        count_0 = 0;
        attack_state.collision_result = 0;
        attack_state.remaining_hits = 1;
        zero_velocity_acceleration();
        return;

    case KomachiSpellShortLife:
        attack_state.collision_result = 0;
        attack_state.remaining_hits = 1;
        zero_velocity_acceleration();
        return;

    case KomachiSpellWanderingFuyuurei:
    case KomachiSpellGrudgeJibakurei:
    case KomachiSpellSenbetsuScythe:
        zero_velocity_acceleration();
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_2 = 0;
        return;

    case KomachiSpellYaegiriFerry:
        work_short_0 = 0;
        attack_state.remaining_hits = 0;
        attack_state.collision_result = CollisionHitConfirm;
        zero_velocity_acceleration();
        return;

    case KomachiSpellFushakuShinmyou:
        attack_state.collision_result = 0;
        attack_state.remaining_hits = 1;
        zero_velocity_acceleration();
        state_0 = 0;
        count_1 = 0;
        return;

    case KomachiSpellMugenNoHazama:
        attack_state.remaining_hits = 1;
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        return;

    case KomachiSpellUnlisted212:
    case KomachiSpellUnlisted215:
        attack_state.collision_result = CollisionHitConfirm;
        zero_velocity_acceleration();
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_3 = 0;
        work_short_4 = 0;
        button_held = 1;
        return;

    case KomachiSpellUnlisted213:
        attack_state.collision_result = 0;
        button_held = 1;
        return;

    case KomachiAwakenedJibakureiPatternA:
    case KomachiSenbetsuScythePattern:
    case KomachiSoulGamePatternA:
        zero_velocity_acceleration();
        work_short_0 = 0;
        return;

    case KomachiAwakenedJibakureiPatternB:
        zero_velocity_acceleration();
        flag_0 = 0;
        count_1 = 0;
        return;

    case KomachiSoulGamePatternB:
        zero_velocity_acceleration();
        work_short_0 = 0;
        flag_4 = 0;
        return;

    case FighterStoryEntrance:
        zero_velocity_acceleration();
        play_shared_sound(SystemSoundDash);
        velocity_x = 12.0f;
        work_short_0 = 0;
        velocity_y = 0;
        acceleration_y = 0.5f;
        return;

    case FighterStoryAltEntrance:
        zero_velocity_acceleration();
        play_shared_sound(SystemSoundDash);
        velocity_x = 12.0f;
        work_short_0 = 0;
        velocity_y = 0;
        acceleration_y = 0.5f;
        return;

    default:
        initialize_common_action_entry();
        return;
    }
}
