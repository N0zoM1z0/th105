#include <stddef.h>
#include <deque>
#include "characters/CharacterEx.hpp"
#include "characters/FighterCommandBits.hpp"
#include "characters/FighterInputHistory.hpp"

namespace th105 {

typedef char
    FighterPrimaryCommandsOffset[offsetof(Character, primary_command_flags) == 0x724 ? 1 : -1];
typedef char
    FighterSecondaryCommandsOffset[offsetof(Character, secondary_command_flags) == 0x728 ? 1 : -1];

// These values are matcher tokens, not extra sample bits.
enum CommandWildcardToken {
    COMMAND_TOKEN_ANY_DOWN = 0x0b,  // '0': down, including diagonals
    COMMAND_TOKEN_ANY_BUTTON = 0xf0 // 'X': report which of A/B/C/D matched
};

// The arrays are indexed by ASCII character minus '0'. L/R refer to absolute
// directions; only their translation changes with the fighter's facing.
// clang-format off: the rows follow the ASCII ranges
extern const unsigned char g_command_pattern_map_left[44] = {
    COMMAND_TOKEN_ANY_DOWN, INPUT_SAMPLE_DOWN | INPUT_SAMPLE_BACK, INPUT_SAMPLE_DOWN,
    INPUT_SAMPLE_DOWN | INPUT_SAMPLE_FORWARD, INPUT_SAMPLE_BACK, INPUT_SAMPLE_NEUTRAL, INPUT_SAMPLE_FORWARD,
    INPUT_SAMPLE_UP | INPUT_SAMPLE_BACK, INPUT_SAMPLE_UP, INPUT_SAMPLE_UP | INPUT_SAMPLE_FORWARD,
    0, 0, 0, 0, 0, 0, 0, // ':' through '@'
    INPUT_SAMPLE_A, INPUT_SAMPLE_B, INPUT_SAMPLE_C, INPUT_SAMPLE_D,
    0, 0, 0, 0, 0, 0, 0, // 'E' through 'K'
    INPUT_SAMPLE_FORWARD, 0, INPUT_SAMPLE_NEUTRAL, 0, 0, 0, INPUT_SAMPLE_BACK, // 'L' through 'R'
    0, 0, 0, 0, 0, COMMAND_TOKEN_ANY_BUTTON, 0, 0, 0
};
extern const unsigned char g_command_pattern_map_right[44] = {
    COMMAND_TOKEN_ANY_DOWN, INPUT_SAMPLE_DOWN | INPUT_SAMPLE_BACK, INPUT_SAMPLE_DOWN,
    INPUT_SAMPLE_DOWN | INPUT_SAMPLE_FORWARD, INPUT_SAMPLE_BACK, INPUT_SAMPLE_NEUTRAL, INPUT_SAMPLE_FORWARD,
    INPUT_SAMPLE_UP | INPUT_SAMPLE_BACK, INPUT_SAMPLE_UP, INPUT_SAMPLE_UP | INPUT_SAMPLE_FORWARD,
    0, 0, 0, 0, 0, 0, 0, // ':' through '@'
    INPUT_SAMPLE_A, INPUT_SAMPLE_B, INPUT_SAMPLE_C, INPUT_SAMPLE_D,
    0, 0, 0, 0, 0, 0, 0, // 'E' through 'K'
    INPUT_SAMPLE_BACK, 0, INPUT_SAMPLE_NEUTRAL, 0, 0, 0, INPUT_SAMPLE_FORWARD, // 'L' through 'R'
    0, 0, 0, 0, 0, COMMAND_TOKEN_ANY_BUTTON, 0, 0, 0
};
// clang-format on

unsigned char Character::match_command(const char *pattern, int length, int window)
{
    typedef std::deque<short>::const_iterator InputIterator;

    InputIterator cursor = input_history.end() - static_cast<signed char>(window);
    const InputIterator finish = input_history.end();
    char translated[20];

    if (facing > 0) {
        for (int i = 0; i < static_cast<signed char>(length); ++i)
            translated[i] = g_command_pattern_map_right[pattern[i] - '0'];
    } else {
        for (int i = 0; i < static_cast<signed char>(length); ++i)
            translated[i] = g_command_pattern_map_left[pattern[i] - '0'];
    }

    int pattern_index = 0;
    for (; cursor != finish; ++cursor) {
        unsigned char token = translated[pattern_index];

        if (token == COMMAND_TOKEN_ANY_DOWN) {
            if (((*cursor) & INPUT_SAMPLE_DOWN) != 0) {
                ++pattern_index;
                if (pattern_index == static_cast<signed char>(length))
                    return 1;
            }
        } else if (token < INPUT_SAMPLE_A) {
            if ((static_cast<unsigned char>(*cursor) & INPUT_SAMPLE_DIRECTION_MASK) == token) {
                ++pattern_index;
                if (pattern_index == static_cast<signed char>(length))
                    return 1;

                token = translated[pattern_index];
                if (token >= INPUT_SAMPLE_A &&
                    pattern_index + 1 == static_cast<signed char>(length)) {
                    if (token != COMMAND_TOKEN_ANY_BUTTON) {
                        if ((static_cast<unsigned char>(*cursor) & INPUT_SAMPLE_ABCD_MASK) ==
                            token) {
                            ++pattern_index;
                            if (pattern_index == static_cast<signed char>(length))
                                return 1;
                        }
                    } else if (((*cursor) & INPUT_SAMPLE_ABCD_MASK) != 0) {
                        if (((*cursor) & INPUT_SAMPLE_A) != 0)
                            return 1;
                        if (((*cursor) & INPUT_SAMPLE_B) != 0)
                            return 2;
                        if (((*cursor) & INPUT_SAMPLE_C) != 0)
                            return 3;
                        if ((static_cast<unsigned char>(*cursor) & INPUT_SAMPLE_D) != 0)
                            return 4;
                    }
                }
            } else if (((*cursor) & INPUT_SAMPLE_ABCD_MASK) != 0) {
                pattern_index = 0;
            }
        } else if (token != COMMAND_TOKEN_ANY_BUTTON) {
            if ((static_cast<unsigned char>(*cursor) & INPUT_SAMPLE_ABCD_MASK) == token) {
                ++pattern_index;
                if (pattern_index == static_cast<signed char>(length))
                    return 1;
            }
        } else if (((*cursor) & INPUT_SAMPLE_ABCD_MASK) != 0) {
            ++pattern_index;
            if (pattern_index == static_cast<signed char>(length)) {
                if (((*cursor) & INPUT_SAMPLE_A) != 0)
                    return 1;
                if (((*cursor) & INPUT_SAMPLE_B) != 0)
                    return 2;
                if (((*cursor) & INPUT_SAMPLE_C) != 0)
                    return 3;
                if ((static_cast<unsigned char>(*cursor) & INPUT_SAMPLE_D) != 0)
                    return 4;
            }
        }
    }
    return 0;
}

// Forward, down, forward and down, forward end alike, and a forward still held
// from the last move reads as the start of the former. So the first direction
// must be a tap: this finds the samples right before the motion's last down.
static bool tapped_before_down(std::deque<short> const &history, short direction)
{
    enum { MotionWindow = 20, LongestTap = 12 };
    int at = static_cast<int>(history.size()) - 1;
    int const oldest = at - MotionWindow;
    while (at > oldest && !(history[at] & INPUT_SAMPLE_DOWN))
        --at;
    while (at > oldest && (history[at] & INPUT_SAMPLE_DOWN))
        --at;
    while (at > oldest && (history[at] & INPUT_SAMPLE_DIRECTION_MASK) == INPUT_SAMPLE_NEUTRAL)
        --at;
    int length = 0;
    while (at - length >= 0 && length <= LongestTap &&
           (history[at - length] & INPUT_SAMPLE_DIRECTION_MASK) == direction)
        ++length;
    return length > 0 && length <= LongestTap;
}

void separate_similar_commands(CharacterEx &fighter)
{
    unsigned &commands = fighter.secondary_command_flags;
    unsigned const any_623 = COMMAND_623_A * 15u, any_236 = COMMAND_236_A * 15u;
    unsigned const any_421 = COMMAND_421_A * 15u, any_214 = COMMAND_214_A * 15u;
    if ((commands & any_623) && (commands & any_236) &&
        !tapped_before_down(fighter.input_history, INPUT_SAMPLE_FORWARD))
        commands &= ~any_623;
    if ((commands & any_421) && (commands & any_214) &&
        !tapped_before_down(fighter.input_history, INPUT_SAMPLE_BACK))
        commands &= ~any_421;
}

unsigned char CharacterEx::build_command_flags()
{
    primary_command_flags = 0;
    secondary_command_flags = 0;
    if (match_command("NRNR", 4, 15))
        primary_command_flags |= COMMAND_DOUBLE_TAP_RIGHT;
    if (match_command("NLNL", 4, 15))
        primary_command_flags |= COMMAND_DOUBLE_TAP_LEFT;
    if (match_command("N09", 3, 20))
        primary_command_flags |= COMMAND_HIGH_JUMP_FORWARD;
    if (match_command("N07", 3, 20))
        primary_command_flags |= COMMAND_HIGH_JUMP_BACK;
    if (match_command("N08", 3, 20))
        primary_command_flags |= COMMAND_HIGH_JUMP_NEUTRAL;
    if (match_command("DD", 2, 15))
        primary_command_flags |= COMMAND_DOUBLE_D;

    // X returns the matched button as 1..4 (A, B, C, D).
    unsigned char button = match_command("421X", 4, 20);
    if (button)
        secondary_command_flags |= COMMAND_421_A << (button - 1);
    button = match_command("214X", 4, 20);
    if (button)
        secondary_command_flags |= COMMAND_214_A << (button - 1);
    button = match_command("412X", 4, 20);
    if (button)
        secondary_command_flags |= COMMAND_412_A << (button - 1);
    button = match_command("623X", 4, 20);
    if (button)
        secondary_command_flags |= COMMAND_623_A << (button - 1);
    button = match_command("236X", 4, 20);
    if (button)
        secondary_command_flags |= COMMAND_236_A << (button - 1);
    button = match_command("4136X", 5, 25);
    if (button)
        secondary_command_flags |= COMMAND_4136_A << (button - 1);
    button = match_command("6314X", 5, 25);
    if (button)
        secondary_command_flags |= COMMAND_6314_A << (button - 1);
    button = match_command("2N2X", 4, 15);
    if (button)
        secondary_command_flags |= COMMAND_2N2_A << (button - 1);

    separate_similar_commands(*this);
    return button;
}
}
