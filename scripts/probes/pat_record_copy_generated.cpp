#include "../../src/battle/PatResourceContracts.hpp"

#include <new>

namespace th105 {

void probe_pat_record_copy(void *destination, CharacterFrameData const &source)
{
    new (destination) CharacterFrameData(source);
}

} // namespace th105
