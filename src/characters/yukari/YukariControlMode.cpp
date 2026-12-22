#include "characters/FighterCommandBits.hpp"
#include "YukariControlMode.hpp"
#include "battle/spell/SpellRuntime.hpp"
#include <deque>
#include "characters/RosterFighters.hpp"
#include "characters/yukari/YukariActions.hpp"

using namespace th105;

namespace th105 {

#define RANDOM_BELOW(n) static_cast<unsigned>(selector_random_roll(n))
#define READY (current_action == FighterStoryIdle || current_action == FighterStand)

} // namespace th105

void Yukari::update_control_mode()
{
    float params[3];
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

    if (current_action > FighterLastBeforeHitReaction && current_action < FighterStandingGuardFirst) {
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
    if (hand_count < 1)
        return;

    switch (hand[0].record_id) {
    case YukariStoryDopplerEffect + DifficultyEasy: case YukariStoryDopplerEffect + DifficultyNormal:
    case YukariStoryDopplerEffect + DifficultyHard: case YukariStoryDopplerEffect + DifficultyLunatic:
        if (control_phase == 0 && READY) {
            set_action(FighterStorySpellDeclare);
            control_phase = 1;
            return;
        }
        if (control_phase == 1) {
            if (attack_state.opponent->attack_state.health > 0) {
                if (READY) {
                    face_opponent_and_flip_horizontal_velocity();
                    set_action(YukariDopplerEffectPattern);
                    control_phase = 1;
                    return;
                }
            } else {
                control_phase = 1;
            }
        }
        return;

    case YukariStorySplitEverything + DifficultyEasy: case YukariStorySplitEverything + DifficultyNormal:
    case YukariStorySplitEverything + DifficultyHard: case YukariStorySplitEverything + DifficultyLunatic:
        if (control_phase == 0 && READY) {
            set_action(FighterStorySpellDeclare);
            control_phase = 1;
            return;
        }
        if (control_phase == 1 && READY) {
            face_opponent_and_flip_horizontal_velocity();
            set_action(YukariSplitEverythingPatternA);
            control_phase = 2;
            return;
        }
        if (control_phase == 2 && READY) {
            face_opponent_and_flip_horizontal_velocity();
            set_action(YukariSplitEverythingPatternB);
            control_phase = 1;
            return;
        }
        return;

    case YukariStoryHikouchuuNest + DifficultyEasy: case YukariStoryHikouchuuNest + DifficultyNormal:
    case YukariStoryHikouchuuNest + DifficultyHard: case YukariStoryHikouchuuNest + DifficultyLunatic:
        if (control_phase >= 1) {
            --story_ambush_recast_ticks;
            if (story_ambush_recast_ticks <= 0 &&
                (current_action == FighterStoryIdle || current_action == FighterStoryWalkForward ||
                 current_action == FighterStoryWalkBackward ||
                 (current_action >= FighterStoryJump && current_action <= FighterStoryJump + 2 &&
                  sequence_index > 0) ||
                 current_action == FighterStoryFall)) {
                face_opponent_and_flip_horizontal_velocity();
                set_action(CAST_STORY_AMBUSH);
                return;
            }
        }
        if (story_ambush_ticks > 0) {
            if (attack_state.owner_fighter->attack_state.health <= 0)
                story_ambush_ticks = 0;
            int period;
            switch (g_battle_difficulty) {
            case DifficultyLunatic: period = 6; break;
            case DifficultyHard: period = 8; break;
            case DifficultyNormal: period = 9; break;
            case DifficultyEasy: period = 10; break;
            }
            if (story_ambush_ticks % period == 0) {
                params[0] = 0.0f;
                params[1] = 0.0f;
                params[2] = 0.0f;
                spawn_owned_object_via_manager(
                    STORY_AMBUSH_GAP,
                    static_cast<float>(position_x + (100.0 - static_cast<float>(RANDOM_BELOW(300))) * static_cast<float>(facing)),
                    static_cast<float>((position_y + 300.0) - static_cast<float>(RANDOM_BELOW(400))),
                    static_cast<unsigned char>(facing),
                    -1,
                    params,
                    3);
            }
            --story_ambush_ticks;
        }
        if (control_phase == 0 && READY) {
            set_action(FighterStorySpellDeclare);
            control_phase = 1;
            return;
        }
        if (control_phase == 1) {
            if (attack_state.opponent->attack_state.health > 0 && READY) {
                face_opponent_and_flip_horizontal_velocity();
                if (facing == 1) {
                    if (position_x < 180.0f) {
                        set_action(FighterStoryWalkForward);
                        motion_x = 5.0f;
                        control_delay = static_cast<short>(selector_random_roll(30) + 30);
                        return;
                    } else {
                        if (RANDOM_BELOW(100) > 50) {
                            set_action(FighterStoryWalkForward);
                            motion_x = 4.0f;
                            control_delay = static_cast<short>(selector_random_roll(30) + 30);
                            return;
                        } else {
                            set_action(FighterStoryWalkBackward);
                            motion_y = -4.0f;
                            control_delay = static_cast<short>(selector_random_roll(30) + 30);
                            return;
                        }
                    }
                } else {
                    if (position_x > 1100.0f) {
                        set_action(FighterStoryWalkForward);
                        motion_x = 5.0f;
                        control_delay = static_cast<short>(selector_random_roll(30) + 30);
                        return;
                    } else {
                        if (RANDOM_BELOW(100) > 50) {
                            set_action(FighterStoryWalkForward);
                            motion_x = 4.0f;
                            control_delay = static_cast<short>(selector_random_roll(30) + 30);
                            return;
                        } else {
                            set_action(FighterStoryWalkBackward);
                            motion_y = -4.0f;
                            control_delay = static_cast<short>(selector_random_roll(30) + 30);
                            return;
                        }
                    }
                }
            } else {
                if ((current_action == FighterStoryWalkForward || current_action == FighterStoryWalkBackward) && control_delay <= 0) {
                    control_phase = 2;
                    set_action(FighterStoryIdle);
                    return;
                }
            }
        }
        if (control_phase == 2 && READY) {
            face_opponent_and_flip_horizontal_velocity();
            control_step = static_cast<short>(selector_random_roll(3));
            if (control_step == 0) {
                if ((position_x >= 640.0f && facing == 1) || (position_x <= 640.0f && facing == -1)) {
                    policy_x = -static_cast<float>(RANDOM_BELOW(3)) - 6.0;
                    policy_y = static_cast<float>(RANDOM_BELOW(4)) + 8.0;
                    policy_scale = 0.2f;
                    set_action(FighterStoryJump + 2);
                    control_phase = 1;
                    return;
                } else {
                    policy_y = static_cast<float>(RANDOM_BELOW(4)) + 8.0;
                    policy_scale = 0.2f;
                    policy_x = static_cast<float>(RANDOM_BELOW(3)) + 6.0;
                    set_action(FighterStoryJump + 1);
                    control_phase = 1;
                    return;
                }
            }
            if (control_step == 1) {
                policy_y = static_cast<float>(RANDOM_BELOW(4)) + 8.0;
                policy_scale = 0.2f;
                policy_x = static_cast<float>(RANDOM_BELOW(3)) + 6.0;
                set_action(FighterStoryJump + 1);
                control_phase = 1;
                return;
            }
            if (control_step == 2) {
                if (position_x <= 640.0f) {
                    facing = 1;
                    policy_x = static_cast<float>(RANDOM_BELOW(3)) + 6.0;
                    policy_y = static_cast<float>(RANDOM_BELOW(4)) + 8.0;
                    policy_scale = 0.2f;
                    control_phase = 1;
                    set_action(FighterStoryJump + 1);
                } else {
                    facing = -1;
                    policy_x = static_cast<float>(RANDOM_BELOW(3)) + 6.0;
                    policy_y = static_cast<float>(RANDOM_BELOW(4)) + 8.0;
                    policy_scale = 0.2f;
                    control_phase = 1;
                    set_action(FighterStoryJump + 1);
                }
                control_phase = 1;
                return;
            }
        }
        return;

    case YukariStoryFrenziedFlyer + DifficultyEasy: case YukariStoryFrenziedFlyer + DifficultyNormal:
    case YukariStoryFrenziedFlyer + DifficultyHard: case YukariStoryFrenziedFlyer + DifficultyLunatic:
        if (attack_state.health <= attack_state.max_health * static_cast<double>(0.33f)) {
            if (story_crossfire_cooldown <= 0) {
                switch (g_battle_difficulty) {
                case DifficultyLunatic: story_crossfire_cooldown = 60; break;
                case DifficultyHard: story_crossfire_cooldown = 65; break;
                case DifficultyNormal:
                case DifficultyEasy: story_crossfire_cooldown = 70; break;
                }
                params[0] = 0.0f;
                params[1] = 0.0f;
                params[2] = 0.0f;
                spawn_owned_object_via_manager(
                    STORY_CROSSFIRE,
                    attack_state.opponent->position_x,
                    static_cast<float>(attack_state.opponent->position_y + 100.0),
                    static_cast<unsigned char>(facing),
                    1,
                    params,
                    3);
            }
            --story_crossfire_cooldown;
        }
        if (story_edge_barrage_ticks > 0) {
            if (story_edge_barrage_ticks % 10 == 0) {
                dispatch_character_wave_handle(22);
                float burst[3];
                burst[0] = 0.0f;
                burst[1] = 40.0f;
                burst[2] = 1.0f;
                if (story_edge_barrage_row == 0) {
                    spawn_owned_object_via_manager(
                        STORY_CROSSFIRE,
                        static_cast<float>((facing == -1) * 1280.0),
                        static_cast<float>(position_y + 100.0),
                        static_cast<unsigned char>(facing),
                        1,
                        burst,
                        3);
                } else {
                    double off = story_edge_barrage_row * 75.0;
                    spawn_owned_object_via_manager(
                        STORY_CROSSFIRE,
                        static_cast<float>((facing == -1) * 1280.0),
                        static_cast<float>(off + (position_y + 100.0)),
                        static_cast<unsigned char>(facing),
                        1,
                        burst,
                        3);
                    spawn_owned_object_via_manager(
                        STORY_CROSSFIRE,
                        static_cast<float>((facing == -1) * 1280.0),
                        static_cast<float>((position_y + 100.0) - story_edge_barrage_row * 75.0),
                        static_cast<unsigned char>(facing),
                        1,
                        burst,
                        3);
                }
                ++story_edge_barrage_row;
            }
            --story_edge_barrage_ticks;
        }
        if (control_phase == 0 && READY) {
            set_action(FighterStorySpellDeclare);
            control_phase = 1;
            return;
        }
        if (control_phase == 1 && READY) {
            face_opponent_and_flip_horizontal_velocity();
            if (attack_state.health <= attack_state.max_health * static_cast<double>(0.33f)) {
                ++control_count;
                control_phase = 2;
                set_action(CAST_STORY_EDGE_BARRAGE);
                return;
            }
            if (control_count % 2 == 0) {
                control_phase = 2;
                ++control_count;
                set_action(YukariFrenziedFlyerPattern);
                return;
            }
            control_phase = 2;
            ++control_count;
            set_action(CAST_STORY_EDGE_BARRAGE);
            return;
        }
        if (control_phase == 2 && READY) {
            face_opponent_and_flip_horizontal_velocity();
            control_step = static_cast<short>(selector_random_roll(3));
            if (control_step == 0) {
                if ((position_x >= 640.0f && facing == 1) || (position_x <= 640.0f && facing == -1)) {
                    policy_x = -static_cast<float>(RANDOM_BELOW(3)) - 6.0;
                    policy_y = static_cast<float>(RANDOM_BELOW(4)) + 8.0;
                    policy_scale = 0.3f;
                    set_action(FighterStoryJump + 2);
                    control_phase = 1;
                    return;
                } else {
                    policy_y = static_cast<float>(RANDOM_BELOW(4)) + 8.0;
                    policy_scale = 0.3f;
                    policy_x = static_cast<float>(RANDOM_BELOW(3)) + 6.0;
                    set_action(FighterStoryJump + 1);
                    control_phase = 1;
                    return;
                }
            }
            if (control_step == 1) {
                policy_y = static_cast<float>(RANDOM_BELOW(4)) + 8.0;
                policy_scale = 0.3f;
                policy_x = static_cast<float>(RANDOM_BELOW(3)) + 6.0;
                set_action(FighterStoryJump + 1);
                control_phase = 1;
                return;
            }
            if (control_step == 2) {
                if (position_x <= 640.0f) {
                    facing = 1;
                    policy_x = static_cast<float>(RANDOM_BELOW(3)) + 6.0;
                    policy_y = static_cast<float>(RANDOM_BELOW(4)) + 8.0;
                } else {
                    facing = -1;
                    policy_x = static_cast<float>(RANDOM_BELOW(3)) + 6.0;
                    policy_y = static_cast<float>(RANDOM_BELOW(4)) + 8.0;
                }
                control_phase = 1;
                policy_scale = 0.3f;
                set_action(FighterStoryJump + 1);
                control_phase = 1;
                return;
            }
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

    case YukariStoryYakumoNest + DifficultyEasy: case YukariStoryYakumoNest + DifficultyNormal:
    case YukariStoryYakumoNest + DifficultyHard: case YukariStoryYakumoNest + DifficultyLunatic:
        if (current_action == STORY_FINALE && sequence_index == 2) {
            if (finale_ring_tick % 300 == 0) {
                float count;
                switch (g_battle_difficulty) {
                case DifficultyLunatic: count = 10.0f; break;
                case DifficultyHard: count = 8.0f; break;
                case DifficultyNormal: count = 6.0f; break;
                case DifficultyEasy: count = 6.0f; break;
                }
                float const phase = static_cast<float>(RANDOM_BELOW(360));
                for (float n = 0.0f; n < count; n += 1.0) {
                    params[0] = static_cast<float>(n * (360.0 / count) + phase);
                    params[1] = static_cast<float>(360.0 / count);
                    params[2] = 1.0f;
                    spawn_owned_object_via_manager(
                        STORY_FINALE_RING,
                        position_x,
                        static_cast<float>(position_y + 100.0),
                        static_cast<unsigned char>(facing),
                        1,
                        params,
                        3);
                }
                params[2] = 5.0f;
                spawn_owned_object_via_manager(
                    STORY_FINALE_RING,
                    position_x,
                    static_cast<float>(position_y + 100.0),
                    static_cast<unsigned char>(facing),
                    1,
                    params,
                    3);
                dispatch_character_wave_handle(53);
            }
            ++finale_ring_tick;
        }
        if (control_phase == 0 && READY) {
            set_action(YukariYakumoNestPattern);
            control_phase = 1;
            return;
        }
        return;
    }
}

namespace th105 {

#undef READY
#undef RANDOM_BELOW

} // namespace th105
