#include <vector>

// Library instantiation, compiled without /GL so LTCG cannot change its
// calling convention.
template class std::vector<unsigned int>;
