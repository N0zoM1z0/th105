#include <stddef.h>
#include <deque>
#include "characters/CharacterEx.hpp"

namespace th105 {

// The command alphabet uses ASCII '0' through 'X'. Only the horizontal
// symbols L and R differ between the target's two orientation tables.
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
    primary_command_flags=0; secondary_command_flags=0;
    if(match_command("NRNR",4,15)) primary_command_flags|=1;
    if(match_command("NLNL",4,15)) primary_command_flags|=2;
    if(match_command("N09",3,20)) primary_command_flags|=0x10;
    if(match_command("N07",3,20)) primary_command_flags|=8;
    if(match_command("N08",3,20)) primary_command_flags|=4;
    if(match_command("DD",2,15)) primary_command_flags|=0x20;
    unsigned char r=match_command("421X",4,20); if(r) secondary_command_flags|=0x1000u<<(r-1);
    r=match_command("214X",4,20); if(r) secondary_command_flags|=0x10u<<(r-1);
    r=match_command("412X",4,20); if(r) secondary_command_flags|=0x10000u<<(r-1);
    r=match_command("623X",4,20); if(r) secondary_command_flags|=0x100u<<(r-1);
    r=match_command("236X",4,20); if(r) secondary_command_flags|=1u<<(r-1);
    r=match_command("4136X",5,25); if(r) secondary_command_flags|=0x100000u<<(r-1);
    r=match_command("6314X",5,25); if(r) secondary_command_flags|=0x1000000u<<(r-1);
    r=match_command("2N2X",4,15); if(r) secondary_command_flags|=0x10000000u<<(r-1);
    return r;
}
}
