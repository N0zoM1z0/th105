#include <string>

// allocator<char>::allocate with its overflow path.
template __forceinline char *std::_Allocate<char>(size_t, char *);

#include "FontMarkupStringOperations.cpp"
