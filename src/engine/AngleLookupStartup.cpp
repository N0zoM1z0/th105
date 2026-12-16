#include <math.h>

#pragma function(cos)

namespace th105 {
extern float g_orientation_cosine_table[3600];
void __cdecl mt19937_seed_u32(unsigned seed);

namespace {

struct AngleLookupStartup {
    AngleLookupStartup()
    {
        for (int i = 0; i < 3600; ++i)
            g_orientation_cosine_table[i] = static_cast<float>(cos((i / 10.0) * 3.1415926535 / 180.0));

        g_orientation_cosine_table[0] = 1.0f;
        g_orientation_cosine_table[900] = 0.0f;
        g_orientation_cosine_table[1800] = -1.0f;
        g_orientation_cosine_table[2700] = 0.0f;
        mt19937_seed_u32(0);
    }
};

// The original CRT initializes the lookup tables before WinMain. Application
// bootstrap later reseeds MT19937 with the current game clock.
AngleLookupStartup angle_lookup_startup;

} // namespace
} // namespace th105
