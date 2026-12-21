#include "ProfileDeckResourceLifetime.hpp"

namespace th105 {

SpellCardResources::SpellCardResources()
{
}

SpellCardResources::~SpellCardResources()
{
}

typedef char SpellCardResources_size[
    sizeof(SpellCardResources) == 0x20 ? 1 : -1];

} // namespace th105
