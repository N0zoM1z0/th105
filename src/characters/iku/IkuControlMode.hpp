#ifndef TH105_IKU_CONTROL_MODE_HPP
#define TH105_IKU_CONTROL_MODE_HPP
namespace th105 {

int __cdecl selector_random_roll(int limit);
float __cdecl lookup_orientation_cosine_quantized_abs(float phase);
extern int g_battle_difficulty;
}
#endif
