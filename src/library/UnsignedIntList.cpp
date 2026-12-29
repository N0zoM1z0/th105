#include <list>

// Library instantiation, compiled without /GL so LTCG cannot change its
// calling convention.
template class std::list<unsigned int>;
