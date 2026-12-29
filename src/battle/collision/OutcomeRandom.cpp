#include "engine/Mt19937.hpp"
#include "battle/collision/OutcomeRandom.hpp"
namespace th105 {

int __cdecl selector_random_roll(int limit)
{
    const unsigned value = mt19937_next_u32();
    return value / (0xffffffffU / limit);
}

} // namespace th105
