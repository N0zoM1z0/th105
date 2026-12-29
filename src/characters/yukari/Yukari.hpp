#pragma once

#include "characters/CharacterEx.hpp"

// The Yukari fighter (RTTI .?AVYukari@@); its own state follows CharacterEx at +0x7A4.
class Yukari : public th105::CharacterEx {
public:
    explicit Yukari(const th105::MatchSetup::Side *setup);
    virtual void update_action();
    virtual void finalize_action();
    virtual void initialize_battle_state();
    virtual void choose_input_action();
    virtual void update_cpu_action_policy();
    virtual void update_control_mode();
    virtual unsigned char handle_character_event(int event_code);

    bool try_ground_dash(int window_value, int bypass_back_dash_window);
    enum WallBackDashSequence { BACK_DASH_WALL_ENTRY = 4, BACK_DASH_CROSS_STAGE = 5 };

    enum GapSkillAction {
        OPEN_CAPTURE_GAP = 540,
        OPEN_RELEASE_GAP = 541,
        OPEN_AIR_CAPTURE_GAP = 542,
        OPEN_AIR_RELEASE_GAP = 543,
        CAST_PAIRED_ORB_B = 545,
        CAST_PAIRED_ORB_C = 546,
        CAST_AIR_PAIRED_ORB_B = 547,
        CAST_AIR_PAIRED_ORB_C = 548
    };
    enum { SHOT_STOCKPILE_GAP = 820, PAIRED_ORB = 821 };
    enum StockpileGapSequence {
        CAPTURE_GAP_OPENING = 0,
        CAPTURE_GAP_ACTIVE = 1,
        CAPTURE_GAP_CLOSING = 2,
        RELEASE_GAP = 3,
        RELEASED_SHOT = 7,
        RELEASED_SHOT_FADE = 8
    };

    enum StoryAction { CAST_STORY_AMBUSH = 730, CAST_STORY_EDGE_BARRAGE = 741, STORY_FINALE = 750 };
    enum StoryObjectAction {
        STORY_AMBUSH_GAP = 920,
        STORY_CROSSFIRE = 930,
        STORY_FINALE_RING = 940,
        RECOVERY_EFFECT = 999
    };

    short recovery_effect_spawned;
    short stored_shot_count;
    unsigned char unread_first_reset_flag;
    unsigned char unread_second_reset_flag;
    float paired_orb_x[2];
    float paired_orb_y[2];
    short paired_orb_count;
    short story_ambush_ticks;
    short story_ambush_recast_ticks;
    short story_crossfire_cooldown;
    short story_edge_barrage_ticks;
    short story_edge_barrage_row;
    short finale_ring_tick;
    __forceinline void aim_shot_b(float cap);
    __forceinline void air_zenji_youchou_a(float speed, float first_x, float first_square,
                                           float second_x, float second_square);
    __forceinline void air_tamatebako(unsigned &control, int x);
    __forceinline void burst_story_split_everything(float *params, int count, double angle,
                                                    int range, int speed_range, double speed);
    __forceinline void charge_shot_b();
    __forceinline void dash_dust(bool reverse);
    __forceinline void dash_effects(bool reverse, double height, bool ahead);
    __forceinline void decelerate(double amount, bool clear);
    __forceinline void difficulty_story_doppler_effect(int period, int extra_modulus);
    __forceinline void diving_gensou_kyousou_ana();
    __forceinline void ensure_recovery_object();
    __forceinline bool at_sequence_start(short seq);
    __forceinline void falling_nikutai_bunkai_ki();
    __forceinline void fan_shot_b(double height, bool air);
    __forceinline void fan_shot_c(int x, double y, float angle);
    __forceinline void finish_story_state();
    __forceinline void ground_shot_b();
    __forceinline void ground_tamatebako(unsigned &control, int frame, int x);
    __forceinline void ground_itarutokoro_seizan(unsigned &control);
    __forceinline void ground_miwaku_no_esa(unsigned &control, int x, double y);
    __forceinline void ground_gensou_kyousou_ana();
    __forceinline void ground_face();
    __forceinline void hold_gensou_manji_gasa(unsigned &control, float angle);
    __forceinline void idle_motion();
    __forceinline void rearm_hit_periodically();
    __forceinline void launch_nikutai_bunkai_ki(float variant);
    __forceinline void launch_story_split_everything(float variant, float vx = 6.0f);
    __forceinline void normal_jump(float vx);
    __forceinline void opening_gensou_kyousou_ana();
    __forceinline void opening_nikutai_bunkai_ki();
    __forceinline void opening_story_split_everything();
    __forceinline void spawn_nikutai_bunkai_ki(float variant);
    __forceinline void spawn_melee(float variant, int layer);
    __forceinline void spawn_story_split_everything(float variant);
    __forceinline void spawn_recovery(float variant);
    __forceinline void spawn_recovery_pair();
    __forceinline void open_shot_stockpile_gap(bool air, StockpileGapSequence sequence, int wave);
    __forceinline void cast_paired_orb(bool air);
    __forceinline bool recover_action();
    __forceinline bool recovery_entry_sequence();
    __forceinline void recovery_land(short action);
    __forceinline void recovery_slide(double step, bool counter_velocity);
    __forceinline void shower_hikouchuu_nest();
    __forceinline void simple_spell(int object, int flash_frame, int flash_x, double flash_y,
                                    int window, int shot_frame, int shot_x, double shot_y,
                                    int wave);
    __forceinline void spawn_offset(int object, int xoff, double height, float *params, int count);
    __forceinline void spell_flash(int xoff, double height, int outcome);
    __forceinline void split_shot_c(int x, double y);
    __forceinline void vanish_gensou_kyousou_ana();
};

typedef char YukariGapSkillOffsets[offsetof(Yukari, stored_shot_count) == 0x7a6 &&
                                           offsetof(Yukari, paired_orb_x) == 0x7ac &&
                                           offsetof(Yukari, paired_orb_y) == 0x7b4 &&
                                           offsetof(Yukari, paired_orb_count) == 0x7bc
                                       ? 1
                                       : -1];
typedef char YukariStoryOffsets[offsetof(Yukari, recovery_effect_spawned) == 0x7a4 &&
                                        offsetof(Yukari, story_ambush_ticks) == 0x7be &&
                                        offsetof(Yukari, story_ambush_recast_ticks) == 0x7c0 &&
                                        offsetof(Yukari, story_crossfire_cooldown) == 0x7c2 &&
                                        offsetof(Yukari, story_edge_barrage_ticks) == 0x7c4 &&
                                        offsetof(Yukari, story_edge_barrage_row) == 0x7c6 &&
                                        offsetof(Yukari, finale_ring_tick) == 0x7c8
                                    ? 1
                                    : -1];
typedef char YukariAllocationSize[sizeof(Yukari) == 0x7cc ? 1 : -1];
