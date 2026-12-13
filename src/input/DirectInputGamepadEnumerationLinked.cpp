#include <vector>

// CreateDevice and the axis callback use the checked iterator directly.
// The four later device lookups share the out-of-line SDK back() member.
extern template std::vector<void *>::reference std::vector<void *>::back();
extern template void std::vector<void *>::push_back(void *const &);
extern template void std::vector<int>::push_back(const int &);

#include "input/DirectInputGamepadBootstrap.cpp"
