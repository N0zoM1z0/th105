#include "battle/animation/PatResourceContracts.hpp"
#include <memory>

// Emit the SDK placement copy used by both PAT deque append paths.
// PatGroup's copy constructor remains compiler-generated.
template void std::_Construct<th105::PatGroup, th105::PatGroup>(th105::PatGroup *,
                                                                const th105::PatGroup &);
