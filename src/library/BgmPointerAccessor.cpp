#include <vector>

namespace th105 {
struct BgmStream;
}

template std::vector<th105::BgmStream *>::reference
    std::vector<th105::BgmStream *>::at(std::size_t);
