#include <deque>

namespace th105 {
struct SceneBootstrapInputBase;
}

// Emit the VC8 pointer-deque append and its map-growth helper out of line.
template void std::deque<th105::SceneBootstrapInputBase *>::push_back(
    th105::SceneBootstrapInputBase *const &);
