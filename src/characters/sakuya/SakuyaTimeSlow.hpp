#pragma once

namespace th105 {

// Down, back, forward + B or C: the opponent and their projectiles move at half
// speed while Sakuya and her knives keep theirs. scripts/build-sakuya-plus.py
// adds the animations of these two actions to sakuya.pat.
enum SakuyaTimeSlowAction { SakuyaTimeSlowShort = 580, SakuyaTimeSlowLong = 581 };

enum { TimeSlowShortTicks = 120, TimeSlowLongTicks = 180 };
enum { TimeSlowShortSpirit = 200, TimeSlowLongSpirit = 400 };

} // namespace th105
