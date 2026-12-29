#pragma once

namespace th105 {
// A sound effect handle; a character owns an array of 64 (its wave_handles).
struct WaveHandle {
    unsigned value;
    WaveHandle() : value(0) {}
};
}
