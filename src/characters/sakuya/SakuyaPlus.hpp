#pragma once

class Sakuya;

namespace th105 {

// Down, back, forward + B slows the opponent and their projectiles to half
// speed; + C stops them. scripts/build-plus.py adds the animations of
// these two actions to sakuya.pat.
enum SakuyaTimeAction { SakuyaTimeSlow = 580, SakuyaTimeStop = 581 };

enum { TimeSlowTicks = 120, TimeStopTicks = 90 };
enum { TimeSlowSpirit = 200, TimeStopSpirit = 400 };
// A knife thrown while time is stopped flies this long, then hangs in the air.
enum { TimeStopKnifeFlightFrames = 8 };

// Each throw draws one style for all of its knives.
enum SakuyaKnifeStyle {
    KnifeStyleSilver,  // white: straight
    KnifeStyleTimeLag, // blue: halts, then darts at the opponent
    KnifeStyleSeeker,  // red: each rebound aims at the opponent, and there is one more
    KnifeStyleSplit,   // green: the first rebound makes three of it
    KnifeStyleCurve,   // violet: bends towards the opponent
    KnifeStyleCount
};

// By Character::player_index; drawn in Sakuya::finalize_action before a throw.
extern signed char g_sakuya_knife_styles[2];

void draw_knife_style(Sakuya &sakuya);
void update_knife_time(Sakuya &sakuya);
bool start_time_command(Sakuya &sakuya, short window);

} // namespace th105
