#include <string>

// Keep allocator<char>::allocate as an ordinary callable member, with its
// overflow and bad_alloc path inlined from the SDK allocation helper.
template __forceinline char *std::_Allocate<char>(size_t, char *);

#include "FontMarkupStringOperations.cpp"
