#include <vector>

namespace th105 { struct BgmStreamAllocationView; }

template std::vector<th105::BgmStreamAllocationView *>::reference
    std::vector<th105::BgmStreamAllocationView *>::at(std::size_t);
