#include "characters/FighterCommandBits.hpp"
#include "battle/BattleState.hpp"
#include "battle/collision/OutcomeRandom.hpp"
#include "battle/spell/Spell.hpp"
#include <deque>
#include "characters/RosterFighters.hpp"
#include "characters/tenshi/TenshiActions.hpp"
#include "characters/CpuPolicyMacros.hpp"

using namespace th105;
void Tenshi::update_control_mode()
{
    --control_delay;
    primary_command_flags = 0;
    secondary_command_flags = 0;
    input_horizontal = 0;
    input_vertical = 0;
    input_a = 0;
    input_b = 0;
    input_c = 0;
    input_d = 0;
    input_ab = 0;
    input_bc = 0;
    if (current_action > FighterLastBeforeHitReaction &&
        current_action < FighterStandingGuardFirst) {
        control_step = 0;
        control_phase = 0;
        cpu_input_plan = CPU_PLAN_UNSELECTED;
        control_delay = 0;
        cpu_combo_roll = 0;
    }
    if (current_action <= FighterGuardOrRecoveryEnd - 1) {
        control_step = 0;
        cpu_combo_roll = 0;
    }
    if (attack_state.opponent->attack_state.health <= 0)
        return;
    if (current_action >= FighterHitReactionFirst &&
        current_action <= FighterGuardOrRecoveryEnd - 1) {
        control_phase = 0;
        control_step = 0;
    }
    if (hand_count < 1)
        return;
    switch (hand[0].record_id) {
    case TenshiStorySkyStone + DifficultyEasy:
    case TenshiStorySkyStone + DifficultyNormal:
    case TenshiStorySkyStone + DifficultyHard:
    case TenshiStorySkyStone + DifficultyLunatic:
        if (control_phase == 0 && current_action == FighterStoryIdle) {
            set_action(FighterStorySpellDeclare);
            control_phase = 1;
            return;
        }
        if (attack_state.opponent->attack_state.health <= 0)
            return;
        if (control_phase == 1 && IDLE_OR_STANDING) {
            face_opponent_and_flip_horizontal_velocity();
            control_phase = 2;
            set_action(TenshiSkyStonePattern);
            return;
        }
        if (control_phase == 2 && IDLE_OR_STANDING) {
            face_opponent_and_flip_horizontal_velocity();
            if (position_x <= 640.0f) {
                policy_x = RANDOM_BELOW(12) * static_cast<float>(facing);
                policy_y = static_cast<float>(RANDOM_BELOW(4)) + 12.0;
            } else {
                policy_x = -static_cast<float>(RANDOM_BELOW(12)) * facing;
                policy_y = static_cast<float>(RANDOM_BELOW(4)) + 12.0;
            }
            policy_scale = 0.35f;
            set_action(FighterStoryJump);
            control_phase = 1;
            return;
        }
        return;
    case TenshiStoryMotherEarth + DifficultyEasy:
    case TenshiStoryMotherEarth + DifficultyNormal:
    case TenshiStoryMotherEarth + DifficultyHard:
    case TenshiStoryMotherEarth + DifficultyLunatic:
        if (control_phase == 0 && current_action == FighterStoryIdle) {
            set_action(FighterStorySpellDeclare);
            control_phase = 1;
            return;
        }
        if (attack_state.opponent->attack_state.health <= 0)
            return;
        if (control_phase == 1 &&
            (current_action == FighterStand || current_action == FighterStoryIdle))
            set_action(TenshiMotherEarthPattern);
        return;
    case TenshiStoryEarthCalmingStone + DifficultyEasy:
    case TenshiStoryEarthCalmingStone + DifficultyNormal:
    case TenshiStoryEarthCalmingStone + DifficultyHard:
    case TenshiStoryEarthCalmingStone + DifficultyLunatic: {
        if (control_phase == 0 && current_action == FighterStoryIdle) {
            set_action(FighterStorySpellDeclare);
            control_phase = 1;
            return;
        }
        if (attack_state.opponent->attack_state.health <= 0)
            return;
        if (control_phase != 1)
            return;
        // The period is uninitialized outside 0 to 3.
        int period;
        switch (g_battle_difficulty) {
        case DifficultyLunatic:
            period = 50;
            break;
        case DifficultyHard:
            period = 60;
            break;
        case DifficultyNormal:
            period = 80;
            break;
        case DifficultyEasy:
            period = 120;
            break;
        }
        float params[3];
        if (pillar_rain_tick % period == 0) {
            params[SpawnParamHeading] = static_cast<float>(RANDOM_BELOW(40)) + 70.0;
            params[SpawnParamSpeed] = 6.0f;
            params[SpawnParamVariant] = 9.0f;
            spawn_owned_object_via_manager(TenshiStoryObjectEarthCalmingStone,
                                           static_cast<float>(RANDOM_BELOW(1000)) + 120.0, 900.0f,
                                           facing, 1, params, 3);
        }
        if (current_action == FighterStand || current_action == FighterStoryIdle) {
            set_action(TenshiEarthCalmingStonePattern);
            return;
        }
        ++pillar_rain_tick;
        return;
    }
    case TenshiStoryWorldOverlook + DifficultyEasy:
    case TenshiStoryWorldOverlook + DifficultyNormal:
    case TenshiStoryWorldOverlook + DifficultyHard:
    case TenshiStoryWorldOverlook + DifficultyLunatic:
        if (control_phase == 0 && current_action == FighterStoryIdle) {
            set_action(FighterStorySpellDeclare);
            control_phase = 1;
            return;
        }
        if (attack_state.opponent->attack_state.health <= 0)
            return;
        if (control_phase == 1 && IDLE_OR_STANDING) {
            control_phase = 2;
            set_action(TenshiWorldOverlookPattern);
            return;
        }
        if (control_phase == 2 && IDLE_OR_STANDING) {
            face_opponent_and_flip_horizontal_velocity();
            policy_x = static_cast<float>(RANDOM_BELOW(8)) + 5.0;
            policy_y = static_cast<float>(RANDOM_BELOW(4)) + 12.0;
            policy_scale = 0.5f;
            set_action(FighterStoryJump);
            control_phase = 1;
            return;
        }
        return;
    case StoryNoSpellFirst + DifficultyEasy:
    case StoryNoSpellFirst + DifficultyNormal:
    case StoryNoSpellFirst + DifficultyHard:
    case StoryNoSpellFirst + DifficultyLunatic:
    case StoryNoSpellSecond + DifficultyEasy:
    case StoryNoSpellSecond + DifficultyNormal:
    case StoryNoSpellSecond + DifficultyHard:
    case StoryNoSpellSecond + DifficultyLunatic:
        if (current_action == FighterStoryIdle)
            set_action(FighterStand);
        update_cpu_action_policy();
        return;
    case TenshiStoryScarletWeatherRhapsody + DifficultyEasy:
    case TenshiStoryScarletWeatherRhapsody + DifficultyNormal:
    case TenshiStoryScarletWeatherRhapsody + DifficultyHard:
    case TenshiStoryScarletWeatherRhapsody + DifficultyLunatic: {
        if (IDLE_OR_STANDING) {
            set_action(TenshiScarletWeatherRhapsodyPattern);
            return;
        }
        float params[3];
        if (current_action == TenshiScarletWeatherRhapsodyTerrainStage && sequence_index == 1) {
            if (state_3 == 1 && attack_state.health <= 7500) {
                remaining_4 = 2.0f;
                params[SpawnParamHeading] = 0.0f;
                params[SpawnParamSpeed] = 0.0f;
                params[SpawnParamVariant] = 18.0f;
                control_phase = 1;
                state_3 = 2;
                melee_invulnerable_time = 180;
                bullet_invulnerable_time = 180;
                control_delay = 180;
                spawn_owned_object_via_manager(TenshiStoryObjectScarletWeatherRhapsody,
                                               position_x + (facing * 30), position_y + 120.0,
                                               facing, 1, params, 3);
            }
            if (state_3 == 2 && attack_state.health <= 5000) {
                remaining_4 = 2.0f;
                params[SpawnParamHeading] = 0.0f;
                params[SpawnParamSpeed] = 0.0f;
                params[SpawnParamVariant] = 18.0f;
                control_phase = 1;
                state_3 = 3;
                melee_invulnerable_time = 180;
                bullet_invulnerable_time = 180;
                control_delay = 180;
                spawn_owned_object_via_manager(TenshiStoryObjectScarletWeatherRhapsody,
                                               position_x + (facing * 30), position_y + 120.0,
                                               facing, 1, params, 3);
            }
            if (state_3 == 3 && attack_state.health <= 2500) {
                remaining_4 = 2.0f;
                params[SpawnParamHeading] = 0.0f;
                params[SpawnParamSpeed] = 0.0f;
                params[SpawnParamVariant] = 18.0f;
                control_phase = 1;
                state_3 = 4;
                melee_invulnerable_time = 180;
                bullet_invulnerable_time = 180;
                control_delay = 180;
                spawn_owned_object_via_manager(TenshiStoryObjectScarletWeatherRhapsody,
                                               position_x + (facing * 30), position_y + 120.0,
                                               facing, 1, params, 3);
            }
        }
        if (control_phase == 0) {
            state_4 = 0;
            control_delay = 240;
        }
        if (control_phase == 1) {
            state_4 = 1;
            if (attack_state.health >= 7500) {
                if (control_delay <= 0) {
                    control_delay = 120;
                    control_phase = 2;
                    work_short_1 = 0;
                    state_4 = 2;
                }
            } else if (attack_state.health >= 5000) {
                if (control_delay <= 0) {
                    if (control_step == 0) {
                        control_phase = 2;
                        state_4 = 2;
                        control_delay = 120;
                        control_step = 1;
                        work_short_1 = 0;
                        return;
                    }
                    if (control_step == 1) {
                        control_phase = 3;
                        control_step = 0;
                        state_4 = 3;
                        work_short_1 = 0;
                        control_delay = 60;
                        return;
                    }
                }
            } else if (attack_state.health >= 2500) {
                if (control_delay <= 0) {
                    if (control_count == 0) {
                        control_delay = 180;
                        control_phase = 4;
                        control_count = 1;
                        control_step = 1;
                        work_short_1 = 0;
                        return;
                    }
                    if (control_step % 3 == 0) {
                        control_delay = 180;
                        control_phase = 4;
                        ++control_step;
                        work_short_1 = 0;
                        return;
                    }
                    if (RANDOM_BELOW(100) < 50) {
                        ++control_step;
                        control_delay = 240;
                        work_short_1 = 0;
                        control_phase = 2;
                        state_4 = 2;
                        return;
                    } else {
                        ++control_step;
                        control_delay = 240;
                        work_short_1 = 0;
                        control_phase = 3;
                        state_4 = 3;
                        return;
                    }
                }
            } else if (control_delay <= 0) {
                work_short_1 = 0;
                control_delay = 60;
                if (g_battle_difficulty == DifficultyEasy)
                    control_delay = 120;
                control_phase = 7;
                state_4 = 4;
                return;
            }
        }
        if (control_phase == 2) {
            state_4 = 2;
            if (control_delay <= 0) {
                work_short_1 = 0;
                state_4 = 0;
                control_phase = 6;
                control_delay = 60;
                return;
            }
        }
        if (control_phase == 3) {
            state_4 = 3;
            if (control_delay <= 0) {
                work_short_1 = 0;
                state_4 = 0;
                control_phase = 6;
                control_delay = 60;
                return;
            }
        }
        if (control_phase == 4) {
            state_4 = 4;
            if (control_delay <= 0) {
                work_short_1 = 0;
                state_4 = 5;
                control_phase = 5;
                control_delay = 180;
                return;
            }
        }
        if (control_phase == 5) {
            state_4 = 5;
            if (control_delay <= 0) {
                work_short_1 = 0;
                state_4 = 0;
                control_phase = 6;
                control_delay = 60;
                return;
            }
        }
        if (control_phase == 6) {
            state_4 = 0;
            if (control_delay <= 0) {
                work_short_1 = 0;
                state_4 = 1;
                control_phase = 1;
                control_delay = 120;
                return;
            }
        }
        if (control_phase == 7) {
            state_4 = 4;
            if (control_delay <= 0) {
                work_short_1 = 0;
                state_4 = 6;
                control_phase = 8;
                control_delay = 60;
                return;
            }
        }
        if (control_phase == 8) {
            state_4 = 5;
            if (control_delay <= 0) {
                work_short_1 = 0;
                state_4 = 0;
                control_phase = 1;
                control_delay = 30;
                return;
            }
        }
        return;
    }
    }
}
