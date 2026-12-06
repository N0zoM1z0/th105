#include <vector>

// Keep the SDK growth call at its native member ABI.
extern template void std::vector<unsigned>::_Insert_n(std::vector<unsigned>::iterator,
    std::vector<unsigned>::size_type, const unsigned &);

template void std::vector<unsigned>::push_back(const unsigned &);
