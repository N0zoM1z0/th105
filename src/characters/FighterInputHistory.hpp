#pragma once

namespace th105 {

// One short in the command matcher's history. The live sampler folds facing
// into the horizontal bits; the refill path seeds them from absolute input.
enum FighterInputSampleBits {
    INPUT_SAMPLE_NEUTRAL = 0,
    INPUT_SAMPLE_BACK = 0x001,
    INPUT_SAMPLE_FORWARD = 0x002,
    INPUT_SAMPLE_UP = 0x004,
    INPUT_SAMPLE_DOWN = 0x008,
    INPUT_SAMPLE_A = 0x010,
    INPUT_SAMPLE_B = 0x020,
    INPUT_SAMPLE_C = 0x040,
    INPUT_SAMPLE_D = 0x080,
    INPUT_SAMPLE_AB = 0x100,
    INPUT_SAMPLE_BC = 0x200,
    INPUT_SAMPLE_DIRECTION_MASK = 0x00f,
    INPUT_SAMPLE_ABCD_MASK = 0x0f0
};

enum { FIGHTER_INPUT_HISTORY_SAMPLES = 90 };

} // namespace th105
