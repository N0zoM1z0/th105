#include <vector>

template __declspec(noinline) std::vector<unsigned char>::iterator
std::vector<unsigned char>::insert(iterator, const unsigned char &);
