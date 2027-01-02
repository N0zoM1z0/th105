#pragma once

#include "characters/CharacterEx.hpp"
#include "characters/tomori/TomoriActions.hpp"

// Something she released: the shadow and "My Yesterday" release it again.
struct TomoriCast {
    short action;
    float x, y; // from her feet, in front of her positive
    float heading, speed, variant;
};

// What she looked like and did in one frame.
struct TomoriPose {
    enum { CastLimit = 8 };

    th105::CharacterFrameData *frame;
    short action;
    signed char facing;
    unsigned char hit_reload; // hits of the attack that starts here
    unsigned char cast_count;
    float position_x, position_y;
    float rotation_z, center_x, center_y;
    TomoriCast casts[CastLimit];
};

// What the shadow and "My Yesterday" keep between frames. It is with the
// fighter so that her objects are no larger than the others'.
struct TomoriEcho {
    int echo_serial; // the last pose that was repeated
    float record_x;  // where that pose stood
    short hunt_action, hunt_frame, hunt_ticks, hunt_pause;
};

class Tomori : public th105::CharacterEx {
public:
    explicit Tomori(const th105::MatchSetup::Side *setup);
    virtual void update_action();
    virtual void finalize_action();
    virtual void initialize_battle_state();
    virtual void update_shared_state();
    virtual void choose_input_action();
    virtual void update_cpu_action_policy();
    virtual void update_control_mode();
    virtual unsigned char handle_character_event(int event_code);

    enum LampState { LampFlying, LampStanding, LampOut };
    enum {
        HistorySize = 330,
        ShadowDelay = 9,
        YesterdayFrames = 300,
        LampRelightTicks = 600
    };

    const TomoriPose &pose(int frames_ago) const;
    bool lamp_lit() const { return lamp_state != LampOut; }
    bool in_darkness() const { return blackout_ticks > 0; }
    // The side of the lamp a shadow at x falls to, and how far.
    float shadow_reach(float x) const;
    // Also recorded, so that the shadow follows suit.
    void cast(int action, float x, float y, float heading, float speed, float variant);
    void release(const TomoriCast &cast, float x, float y, signed char direction, bool echo);
    void place_lamp(float x, float y);
    void toss_lamp(float speed_x, float speed_y);
    void put_lamp_out();
    void root_opponent(int ticks);
    void swap_with_shadow(bool explode);

    int serial; // of the newest pose
    TomoriPose poses[HistorySize];
    TomoriPose pending;
    TomoriEcho echoes[2]; // of the shadow and of "My Yesterday"

    short lamp_state;
    short lamp_out_ticks;
    float lamp_x, lamp_y;
    float lamp_velocity_x, lamp_velocity_y;

    unsigned char shadow_present;
    float shadow_x, shadow_y; // written by the shadow
    // The strip of ground the opponent's shadow covers.
    float opponent_shadow_left, opponent_shadow_right;

    short root_ticks;
    float root_x;
    short blackout_ticks;
    short yesterday_ticks;
    short requested_action; // from the CPU's plan
    unsigned char props_spawned;

private:
    void update_movement();
    void update_stage_tricks();
    void arm_attack(int hits);
    void begin_cast(bool airborne);
    bool melee_step(int first_active, unsigned sound);
    bool cast_step(bool airborne);
    void shoot(int count, float lowest, float highest, float spread, int action, float speed);
    void spell_flash(int cost);
    __forceinline void idle_motion();
};
