#include <stddef.h>
#include <deque>
#include "characters/CharacterEx.hpp"
#include "characters/FighterCommandBits.hpp"

namespace th105 {

typedef char FighterPrimaryCommandsOffset[
    offsetof(Character, primary_command_flags) == 0x724 ? 1 : -1];
typedef char FighterSecondaryCommandsOffset[
    offsetof(Character, secondary_command_flags) == 0x728 ? 1 : -1];

// L and R are absolute; their packed input bits swap with facing. Numeric
// directions are relative and translate the same way in both tables.
extern const unsigned char g_command_pattern_map_left[44] = {
    11, 9, 8, 10, 1, 0, 2, 5, 4, 6, 0, 0, 0, 0, 0, 0,
    0, 16, 32, 64, 128, 0, 0, 0, 0, 0, 0, 0, 2, 0, 0, 0,
    0, 0, 1, 0, 0, 0, 0, 0, 240, 0, 0, 0
};
extern const unsigned char g_command_pattern_map_right[44] = {
    11, 9, 8, 10, 1, 0, 2, 5, 4, 6, 0, 0, 0, 0, 0, 0,
    0, 16, 32, 64, 128, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0,
    0, 0, 2, 0, 0, 0, 0, 0, 240, 0, 0, 0
};

unsigned char Character::match_command(
    const char *pattern,
    int length,
    int window)
{
    typedef std::deque<short>::const_iterator InputIterator;

    InputIterator cursor = history_710.end() - static_cast<signed char>(window);
    const InputIterator finish = history_710.end();
    char translated[20];

    if (facing > 0) {
        for (int i = 0; i < static_cast<signed char>(length); ++i)
            translated[i] = g_command_pattern_map_right[
                static_cast<signed char>(pattern[i]) - '0'];
    } else {
        for (int i = 0; i < static_cast<signed char>(length); ++i)
            translated[i] = g_command_pattern_map_left[
                static_cast<signed char>(pattern[i]) - '0'];
    }

    int pattern_index = 0;
    for (; cursor != finish; ++cursor) {
        unsigned char token = translated[pattern_index];

        if (token == 0x0b) {
            if ((static_cast<unsigned char>(*cursor) & 0x08) != 0) {
                ++pattern_index;
                if (pattern_index == static_cast<signed char>(length))
                    return 1;
            }
        } else if (token < 0x10) {
            if ((static_cast<unsigned char>(*cursor) & 0x0f) == token) {
                ++pattern_index;
                if (pattern_index == static_cast<signed char>(length))
                    return 1;

                token = translated[pattern_index];
                if (token >= 0x10 &&
                    pattern_index + 1 == static_cast<signed char>(length)) {
                    if (token != 0xf0) {
                        if ((static_cast<unsigned char>(*cursor) & 0xf0) == token) {
                            ++pattern_index;
                            if (pattern_index == static_cast<signed char>(length))
                                return 1;
                        }
                    } else if ((static_cast<unsigned char>(*cursor) & 0xf0) != 0) {
                        if ((static_cast<unsigned char>(*cursor) & 0x10) != 0)
                            return 1;
                        if ((static_cast<unsigned char>(*cursor) & 0x20) != 0)
                            return 2;
                        if ((static_cast<unsigned char>(*cursor) & 0x40) != 0)
                            return 3;
                        if ((static_cast<unsigned char>(*cursor) & 0x80) != 0)
                            return 4;
                    }
                }
            } else if ((static_cast<unsigned char>(*cursor) & 0xf0) != 0) {
                pattern_index = 0;
            }
        } else if (token != 0xf0) {
            if ((static_cast<unsigned char>(*cursor) & 0xf0) == token) {
                ++pattern_index;
                if (pattern_index == static_cast<signed char>(length))
                    return 1;
            }
        } else if ((static_cast<unsigned char>(*cursor) & 0xf0) != 0) {
            ++pattern_index;
            if (pattern_index == static_cast<signed char>(length)) {
                if ((static_cast<unsigned char>(*cursor) & 0x10) != 0)
                    return 1;
                if ((static_cast<unsigned char>(*cursor) & 0x20) != 0)
                    return 2;
                if ((static_cast<unsigned char>(*cursor) & 0x40) != 0)
                    return 3;
                if ((static_cast<unsigned char>(*cursor) & 0x80) != 0)
                    return 4;
            }
        }
    }
    return 0;
}

unsigned char CharacterEx::build_command_flags()
{
    primary_command_flags = 0;
    secondary_command_flags = 0;
    if (match_command("NRNR", 4, 15)) primary_command_flags |= COMMAND_DOUBLE_TAP_RIGHT;
    if (match_command("NLNL", 4, 15)) primary_command_flags |= COMMAND_DOUBLE_TAP_LEFT;
    if (match_command("N09", 3, 20)) primary_command_flags |= COMMAND_HIGH_JUMP_FORWARD;
    if (match_command("N07", 3, 20)) primary_command_flags |= COMMAND_HIGH_JUMP_BACK;
    if (match_command("N08", 3, 20)) primary_command_flags |= COMMAND_HIGH_JUMP_NEUTRAL;
    if (match_command("DD", 2, 15)) primary_command_flags |= COMMAND_DOUBLE_D;

    // X returns the matched button as 1..4 (A, B, C, D).
    unsigned char button = match_command("421X", 4, 20);
    if (button) secondary_command_flags |= static_cast<unsigned>(COMMAND_421_A) << (button - 1);
    button = match_command("214X", 4, 20);
    if (button) secondary_command_flags |= static_cast<unsigned>(COMMAND_214_A) << (button - 1);
    button = match_command("412X", 4, 20);
    if (button) secondary_command_flags |= static_cast<unsigned>(COMMAND_412_A) << (button - 1);
    button = match_command("623X", 4, 20);
    if (button) secondary_command_flags |= static_cast<unsigned>(COMMAND_623_A) << (button - 1);
    button = match_command("236X", 4, 20);
    if (button) secondary_command_flags |= static_cast<unsigned>(COMMAND_236_A) << (button - 1);
    button = match_command("4136X", 5, 25);
    if (button) secondary_command_flags |= static_cast<unsigned>(COMMAND_4136_A) << (button - 1);
    button = match_command("6314X", 5, 25);
    if (button) secondary_command_flags |= static_cast<unsigned>(COMMAND_6314_A) << (button - 1);
    button = match_command("2N2X", 4, 15);
    if (button) secondary_command_flags |= static_cast<unsigned>(COMMAND_2N2_A) << (button - 1);
    return button;
}
}
