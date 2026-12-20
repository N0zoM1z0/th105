// Keep the original checked-vector growth in the real BGM caller context.
// Inline the allocator's forwarding member, not the checked allocation itself.
#include <vector>

extern template unsigned *std::_Allocate<unsigned>(size_t, unsigned *);
template __forceinline unsigned *std::allocator<unsigned>::allocate(size_type);

#include "BgmStreamAllocationLinked.cpp"
