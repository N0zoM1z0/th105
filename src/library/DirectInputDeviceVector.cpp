#include <vector>

template void std::vector<void *>::push_back(void *const &);
template __declspec(noinline) std::vector<void *>::reference std::vector<void *>::back();
