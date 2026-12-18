#ifndef TH105_YUKARI_CONTROL_MODE_HPP
#define TH105_YUKARI_CONTROL_MODE_HPP

#include <stddef.h>

namespace th105 {

#undef YUKARI_CTRL_CHECK

int __cdecl selector_random_roll(int limit);
extern int g_battle_difficulty;

} // namespace th105

#endif
