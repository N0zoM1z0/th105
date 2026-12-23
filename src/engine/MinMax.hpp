#pragma once

// min, max and clamp that evaluate their arguments, comparing in std::min and
// std::max order. A clamp re-reads the operand after each test, which a
// reference-returning template would not.
#define TH105_MIN(a, b) ((b) < (a) ? (b) : (a))
#define TH105_MAX(a, b) ((a) < (b) ? (b) : (a))
#define TH105_CLAMP(value, low, high) TH105_MAX(TH105_MIN((value), (high)), (low))
