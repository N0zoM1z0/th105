#pragma once

#include "characters/RosterObjectBase.hpp"

class Tomori;

class TomoriObject : public CharacterObjectEx<Tomori, TomoriObject> {
public:
    __forceinline TomoriObject() {}
    virtual void update_action();
    virtual void finalize_action();

private:
    void copy_frame(th105::CharacterFrameData *frame);
    void follow_record(int delay, bool repeat_casts);
    void scale_attack(float factor);
    void update_shadow();
    void hunt();
    void update_opponent_shadow();
    void update_lamp();
    void update_glow();
    void update_darkness();
    void update_pin();
    void update_yesterday();
    void update_butterfly();
    void update_flower();
    void update_fox();
    void update_bird();
    void update_needle();
    void update_rider();
    void update_youkai();
    void update_curtain();
    void update_guard_barrier();
    void burst_into_scraps(int count, float speed);
    // Hits again `pause` frames after the last contact; false once it is spent.
    bool keep_hitting(int pause, int graze_limit);
    void face_opponent();
    bool out_of_stage() const;

    // For the shadow and "My Yesterday".
    int echo_serial; // the last pose that was repeated
    float record_x;  // where that pose stood
    short hunt_action, hunt_frame, hunt_ticks, hunt_pause;
};
